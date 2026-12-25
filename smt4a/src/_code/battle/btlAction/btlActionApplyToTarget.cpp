/* NON_MATCHING: the steps, calls and memory agree with retail (tests/behaviour/smt4a/btlActionApplyToTarget.py); it is
 * one function of 0x3590 bytes in retail, whose locals this file keeps together in a struct. */
#include "battle/BtlActionResolve.h"
#include "battle/BtlDamageAmount.h"
#include <string.h>

#define KEY_REPELLED 0x0100026F
#define KEY_DRAINED 0x01000270
#define KEY_BLOCKED 0x0100028C

#define HELP_INSTANT_KILL 32
#define HELP_WAS_REPELLED 35
#define HELP_ANSWERED_HIT 55
#define HELP_RESISTANCE_LOWERED 65      /* names the element */
#define HELP_NO_RESISTANCE_LEFT 66
#define HELP_SPARED 69
#define HELP_WEAKNESS_CHANGED 70        /* names the element */

#define GAME_FLAG_PARTY_SPARED 0x591    /* only the enemies can fall */

/* BtlCombatantEntryA.properties */
#define BTL_PROPERTY_CHANGES_WEAKNESS 23    /* a hit on its weakness moves the weakness to another element */
#define BTL_PROPERTY_BARRIER 37             /* attacks do no HP damage */
#define BTL_PROPERTY_ANSWERS_HIT 40
#define BTL_PROPERTY_WEAKNESS_ANSWERED 44   /* it has answered a hit on its weakness */

/* BtlUnitA.flags */
#define BTL_UNIT_NOT_COUNTED 0x200
#define BTL_UNIT_SPARED_SHOWN 0x20000
#define BTL_UNIT_ANSWERED 0x80000

#define BTL_ACTION_STATUS_SHAKES 0x400      /* the combatant shows on screen: its model reacts */
#define BTL_ACTION_STATUS_HIT_DOWN 0x800000
#define BTL_STATUS_CANNOT_ANSWER 0x11C0

/* The kinds of pending commands that answer a normal attack and a hit on a weakness, and the latter's skill. */
#define BTL_COMMAND_ANSWER_ATTACK 5
#define BTL_COMMAND_ANSWER_WEAKNESS 7
#define SKILL_ANSWERS_WEAKNESS 0x6A

#define BTL_VALUE_WEAK 0x87D                /* a slot value: weak (2 << 10), 125% */
#define MAXIMUM_DAMAGE 99999

/* One action on one target. */
struct ActionOnTarget {
    BtlMainGlobalsA *owner;
    BtlUnitA *unit;
    const SkillDataRecordA *skill;
    s32 skillId;
    s32 equipmentId;
    s32 itemId;
    s32 attacker;
    s32 aimedAt;         /* the target the action was aimed at */
    s32 target;          /* the one it lands on: the attacker when repelled */
    s32 order;           /* the target's place among the action's targets */
    s32 hit;             /* BtlHitResult, up to BTL_HIT_NULLED */
    s32 critical;        /* BtlCriticalResult */
    s32 frame;
    s32 motionDelay;     /* what the attacker's motion puts before everything the action shows */
    f32 rate;
    u32 ailments;
    u32 cured;
    bool wasRepelled;    /* the target's repelling came from what g_btlAction.entryRepels marks */
    bool selfBlocked;    /* a repelled light or dark attack its own user blocks */
    BattleEntrySummaryA summary;

    /* The hit being applied. */
    s32 index;
    s32 hpDamage, mpDamage, hpHeal, mpHeal;   /* -1: none */
    u32 ailmentsShown;
    bool lands;
    bool dead;
    bool spared;         /* it would have fallen but for GAME_FLAG_PARTY_SPARED */
    bool notSurvived;

    /* The whole action. */
    bool countsDamage;
    s32 hpDealt, mpDealt, hpHealed, mpHealed, hpDrained, mpDrained;
    u32 defeatKind;
    bool physicalHit;
    bool attackHit;      /* a physical or gun attack */

    BtlMainStateA *battle() const { return owner->state; }
    BattleRosterRecordA *record(s32 id) const { return &owner->state->roster[id]; }
    BtlCombatantEntryA *find(s32 id) const { return btlMainFindEntryByListedId(owner->state, id); }
    bool skipsEffects() const { return btlScriptUnitHasFlags(owner->state) != 0; }
    bool attackerIsDefeated() const { return btlUnitTargetIsDefeated(owner, unit, attacker) != 0; }
};

static __inline bool isPresent(s32 listedId)
{
    return listedId < BTL_ENTRY_COUNT;
}

/* The entry a listed id stands for, by the way of its roster record. */
static __inline BtlCombatantEntryA *recordEntry(const ActionOnTarget *action, s32 listedId)
{
    return &action->battle()->entries[action->record(listedId)->action.combatantIndex];
}

static __inline void extendFrames(const ActionOnTarget *action, s32 id, s32 frame, s32 start, s32 end)
{
    btlCommandExtendAnimationWindow(reinterpret_cast<BtlActorRef *>(action->owner),
                                    reinterpret_cast<BtlCommand *>(action->unit), id, frame, start, end);
}

static __inline void showUntil(BtlUnitA *unit, s32 frame)
{
    unit->lastFrame = unit->lastFrame >= frame ? unit->lastFrame : frame;
}

static __inline void queueKey(s32 frame, u32 key)
{
    btlQueueActionMessage(frame, 0, key, 0, 1, 0, 0);
}

static __inline void queueHelp(const ActionOnTarget *action, s32 frame, u32 messageId)
{
    btlQueueHelpMessage(frame + action->motionDelay, reinterpret_cast<u32>(action->unit), 0, messageId, 1);
}

/* btlUnitAddTargetResult and btlUnitClearMatchingPairs, which retail inlines in two of their places. */
static __inline void addTargetResult(BtlMainGlobalsA *owner, s32 target, s32 result)
{
    BtlUnitA *unit = btlUnitGet(&owner->state);
    for (s32 i = 0; i < BTL_UNIT_TARGET_PAIR_COUNT; ++i) {
        if (unit->pairs[i].entry < 0 && unit->pairs[i].value == 0) {
            unit->pairs[i].entry = target;
            unit->pairs[i].value = result;
            return;
        }
    }
}

static __inline void clearTargetResult(BtlMainGlobalsA *owner, s32 target, s32 result)
{
    BtlUnitA *unit = btlUnitGet(&owner->state);
    for (s32 i = 0; i < BTL_UNIT_TARGET_PAIR_COUNT; ++i) {
        if (unit->pairs[i].entry == target && unit->pairs[i].value == result) {
            unit->pairs[i].entry = -1;
            unit->pairs[i].value = 0;
        }
    }
}

static __inline void changeTargetHp(const ActionOnTarget *action, s32 id, s32 change)
{
    btlUnitChangeTargetHp(&action->owner->state, action->unit, id, change);
}

static __inline void raiseTurnResult(BtlUnitA *unit, s32 result)
{
    unit->turnResult = unit->turnResult >= result ? unit->turnResult : result;
}

/* The full-width names of the attack slots 0 to 7: Phys, Gun, Fire, Ice, Elec, Force, Light and Dark. */
static __inline void getElementName(char *name, u32 slot)
{
    switch (slot) {
    case 0:
        strcpy(name, "\x82\x6F\x82\x88\x82\x99\x82\x93");
        break;
    case 1:
        strcpy(name, "\x82\x66\x82\x95\x82\x8E");
        break;
    case 2:
        strcpy(name, "\x82\x65\x82\x89\x82\x92\x82\x85");
        break;
    case 3:
        strcpy(name, "\x82\x68\x82\x83\x82\x85");
        break;
    case 4:
        strcpy(name, "\x82\x64\x82\x8C\x82\x85\x82\x83");
        break;
    case 5:
        strcpy(name, "\x82\x65\x82\x8F\x82\x92\x82\x83\x82\x85");
        break;
    case 6:
        strcpy(name, "\x82\x6B\x82\x89\x82\x87\x82\x88\x82\x94");
        break;
    case 7:
        strcpy(name, "\x82\x63\x82\x81\x82\x92\x82\x8B");
        break;
    }
}

/* How long the attacker's motion runs before the action shows. */
static s32 getMotionDelay(const BtlMainGlobalsA *owner, const BtlUnitA *unit)
{
    if (unit != NULL && !btlScriptUnitHasFlags(owner->state) && unit->entry != NULL && unit->entry->data.marked) {
        const BattleMotionSelection *selection = btlMotionFindSelection(owner->state, unit->entry->data.id);
        if (selection != NULL) {
            const BattleMotionSequence *sequence = btlMotionFindSequence(owner->state, selection->kind, unit->motion);
            if (sequence != NULL) {
                return g_btlAction.motionDelay > 0 ? g_btlAction.motionDelay : sequence->actionDelay;
            }
        }
    }
    return 0;
}

/* ---- The affinity's answer: repelled, drained or nulled ---- */

/* The target that stopped the attack may smirk for it. */
static __inline void rollTargetSmirk(const ActionOnTarget *action)
{
    if (btlRollSmirk(action->target, action->hit, action->critical)) {
        btlTargetMarkSmirk(action->battle(), action->target, 1);
    }
}

/* Marks the smirk as lost, unlike IV only for an attacker that does not have it. */
static __inline void denyAttackerSmirk(const ActionOnTarget *action, const BtlUnitDataA *attacker)
{
    if (!(attacker->statusFlags & BTL_STATUS_SMIRK)) {
        btlTargetMarkSmirk(action->battle(), action->attacker, 0);
    }
}

/* Notes an enemy that repelled or drained the attack. */
static void noteEnemyStoppedAttack(const ActionOnTarget *action, const BtlCombatantEntryA *entry)
{
    BtlMainStateA *battle = action->battle();
    if ((!(battle->stateFlags64.bits & g_btlAction.aiActMask) ||
         !(battle->stateFlags64.bits & g_btlAction.stateFlag1000)) && (entry->flags & g_btlAction.entryEnemy)) {
        battle->stateFlags64.bits |= g_btlAction.enemyStoppedAttack;
        action->battle()->stateFlags64.bits |= g_btlAction.enemyStoppedAttackB;
    }
}

/* Shows a repelled or drained attack on the target it was aimed at. */
static void showNotEffect(const ActionOnTarget *action, s32 index)
{
    if (!isPresent(action->aimedAt)) {
        return;
    }
    if (btlEffectGetNotEffectFrame(g_btlAux) >= 0) {
        s32 option = action->record(action->aimedAt)->action.status & BTL_ACTION_STATUS_SHAKES ? 0 : 2;
        s32 delay = btlEffectGetRepeatDelay(g_btlAux) * (action->order + index);
        btlReflectInitKind10(btlEffectGetNotEffectFrame(g_btlAux) + delay + action->motionDelay, action->unit,
                             action->record(action->aimedAt), action->hit == BTL_HIT_REPELLED ? 0 : 1, option);
        if (action->hit == BTL_HIT_REPELLED && action->wasRepelled) {
            queueHelp(action, btlEffectGetNotEffectFrame(g_btlAux) + delay, HELP_WAS_REPELLED);
        }
    } else {
        queueKey(0, action->hit == BTL_HIT_REPELLED ? KEY_REPELLED : KEY_DRAINED);
    }
}

/* Shows that the target blocked the attack. */
static void showBlocked(const ActionOnTarget *action)
{
    s32 frame = btlEffectGetNumberFrame(g_btlAux, 1);
    frame += btlEffectGetRepeatDelay(g_btlAux) * (action->order + action->index);
    btlAdjustPropertyClamped(action->aimedAt, BTL_STAT_HITS_BLOCKED, 1, 0);
    btlReflectQueueTargetEntryAction(frame + action->motionDelay, 0, action->unit, action->record(action->aimedAt), 4,
                                     0);
    if (action->skipsEffects()) {
        queueKey(frame, KEY_BLOCKED);
    }
}

/* Turns the action on its user. */
static void repel(ActionOnTarget *action)
{
    u8 pierced = 0;
    const BtlCombatantEntryA *target = action->find(action->target);
    const BtlCombatantEntryA *attacker = action->find(action->attacker);

    action->wasRepelled = (target->flags & g_btlAction.entryRepels) != 0;
    rollTargetSmirk(action);
    denyAttackerSmirk(action, &attacker->data);
    extendFrames(action, action->target, action->frame, 15, 30);
    action->frame += 13;
    action->target = action->attacker;
    action->countsDamage = false;

    s32 hit = btlRollHit(action->skillId, action->equipmentId, action->unit->data->actionKind, action->attacker,
                         action->attacker, 0, 0, &pierced);
    if (action->skill != NULL && (action->skill->skillProperties.category == BTL_SLOT_LIGHT ||
                                  action->skill->skillProperties.category == BTL_SLOT_DARK) &&
        (hit == BTL_HIT_REPELLED || hit == BTL_HIT_DRAINED || hit == BTL_HIT_NULLED)) {
        action->selfBlocked = true;
    }
    action->ailments = btlRollAilments(action->skillId, action->itemId, action->attacker, action->attacker);
    if (action->critical == BTL_CRITICAL_HIT) {
        action->rate = mathScaleByCategoryEnabled(action->attacker, 0, action->rate);
    }
    action->critical = BTL_CRITICAL_NONE;
    btlUnitAddTargetResult(action->owner, action->target, BTL_TARGET_AFFECTED);
    noteEnemyStoppedAttack(action, target);
}

/* What becomes of the action before any of its hits land; returns how many of them do. */
static s32 answerAffinity(ActionOnTarget *action, s32 hits)
{
    const SkillEffectRecordA *effect;

    switch (action->hit) {
    case BTL_HIT_REPELLED:
        repel(action);
        hits = 1;
        break;
    case BTL_HIT_DRAINED:
        rollTargetSmirk(action);
        denyAttackerSmirk(action, &action->find(action->attacker)->data);
        extendFrames(action, action->target, action->frame, 15, 30);
        action->frame += 13;
        action->ailments = 0;
        action->countsDamage = false;
        hits = 1;
        noteEnemyStoppedAttack(action, action->find(action->target));
        break;
    case BTL_HIT_NULLED:
        rollTargetSmirk(action);
        denyAttackerSmirk(action, &action->find(action->attacker)->data);
        action->ailments = 0;
        action->countsDamage = false;
        hits = 1;
        if (static_cast<BtlMainStateExtA *>(action->battle())->guestCutInTurns > 0) {
            action->battle()->stateFlags64.bits |= g_btlAction.aiTargetStands;
        }
        break;
    default:
        effect = dataTable11FindById(action->skillId);
        if (effect != NULL && (!(effect->flags & 4) || action->cured != 0)) {
            btlUnitAddTargetResult(action->owner, action->target, BTL_TARGET_AFFECTED);
        }
        break;
    }
    if ((action->ailments & 0x400) && (action->find(action->target)->flags & g_btlAction.entryDemon)) {
        if (gameFlagIsSet(0x4B6)) {
            gameFlagSetValue(0x4B6, 0, 1);
        }
        if (FUN_003f21ec(action->battle()) && !gameFlagIsSet(0x4C6)) {
            gameFlagSetValue(0x4C6, 1, 1);
        }
    }
    if (isPresent(action->target) && (recordEntry(action, action->target)->flags & g_btlAction.entryBlocked)) {
        hits = 0;
        if (action->hit == BTL_HIT_REPELLED) {
            showNotEffect(action, 0);
        }
    }
    return hits;
}

/* ---- One hit ---- */

static __inline s32 replaceAmount(s32 amount, s32 value)
{
    return amount >= 0 ? value : amount;
}

/* Adds what a drained attack would have done to what the target recovers. */
static s32 absorb(const ActionOnTarget *action, s32 heal, s32 damage)
{
    if (damage < 0) {
        return heal;
    }
    heal = heal >= 0 ? heal + damage : damage;
    if (action->record(action->target)->action.combatantIndex >= 0 &&
        (recordEntry(action, action->target)->data.statusFlags & BTL_STATUS_HEALS_ONE) && heal > 1) {
        heal = 1;
    }
    return heal;
}

/* What the hit does to the target's HP and MP. */
static void calculateHit(ActionOnTarget *action, s32 hits)
{
    BtlMainStateExtA *battle;

    action->dead = (action->ailments & (1 << BTL_AILMENT_DEATH)) != 0;
    action->hpDamage = btlCalcHpChange(1, action->skillId, action->equipmentId, action->itemId, action->rate,
                                       action->attacker, action->target, hits, action->critical);
    action->hpHeal = btlCalcHpChange(0, action->skillId, action->equipmentId, action->itemId, action->rate,
                                     action->attacker, action->target, hits, action->critical);
    action->mpDamage = btlCalcMpChange(1, action->skillId, action->equipmentId, action->itemId, action->rate,
                                       action->attacker, action->target);
    action->mpHeal = btlCalcMpChange(0, action->skillId, action->equipmentId, action->itemId, action->rate,
                                     action->attacker, action->target);

    /* The debug menu's overrides. */
    battle = static_cast<BtlMainStateExtA *>(action->battle());
    if (battle->stateFlags64.bits & g_btlAction.enemiesTakeOne) {
        if (action->record(action->target)->action.combatantIndex >= 0 &&
            (recordEntry(action, action->target)->flags & g_btlAction.entryEnemy)) {
            action->hpDamage = replaceAmount(action->hpDamage, 1);
            action->mpDamage = replaceAmount(action->mpDamage, 1);
        }
    } else {
        s32 amount = battle->markerMasks.bits & g_btlAction.maximumDamage ? MAXIMUM_DAMAGE : battle->debugDamage;
        if (amount != 0) {
            action->hpDamage = replaceAmount(action->hpDamage, amount);
            action->hpHeal = replaceAmount(action->hpHeal, amount);
            action->mpDamage = replaceAmount(action->mpDamage, amount);
            action->mpHeal = replaceAmount(action->mpHeal, amount);
        }
    }
    if (action->unit->mode == 5 && action->hpDamage >= 0) {
        action->hpDamage = btlFindEntryValue(action->attacker, BTL_STAT_DAMAGE_TAKEN);
    }

    if (action->hit == BTL_HIT_DRAINED) {
        action->hpHeal = absorb(action, action->hpHeal, action->hpDamage);
        action->mpHeal = absorb(action, action->mpHeal, action->mpDamage);
        action->hpDamage = -1;
        action->mpDamage = -1;
        action->dead = false;
    } else {
        action->hpDamage = action->hpDamage > MAXIMUM_DAMAGE ? MAXIMUM_DAMAGE : action->hpDamage;
        action->mpDamage = action->mpDamage > MAXIMUM_DAMAGE ? MAXIMUM_DAMAGE : action->mpDamage;
    }
    if (action->hit == BTL_HIT_NULLED) {
        action->hpDamage = -1;
        action->mpDamage = -1;
        action->dead = false;
    } else if (action->hpDamage > 0 && btlFindEntryValue(action->target, BTL_PROPERTY_BARRIER) > 0) {
        action->hpDamage = 0;
    }
}

/* The frame at which the hit starts. */
static s32 getHitDelay(const ActionOnTarget *action)
{
    s32 delay = btlEffectGetRepeatDelay(g_btlAux) * (action->order + action->index);
    if (action->unit->delaysTargets == 1) {
        delay = btlEffectGetRepeatDelay(g_btlAux) + action->record(action->target)->action.delay;
    }
    return action->skipsEffects() ? 0 : delay;
}

/* Lets a passive skill save the target from the blow that would defeat it; it works once an action. */
static bool surviveBlow(const ActionOnTarget *action)
{
    BtlCombatantEntryA *entry = recordEntry(action, action->target);

    if (entry->survivalSkill == 0) {
        s32 kind = btlSelectSurvivalSkill(action->target);
        if (kind > 0) {
            entry->survivalSkill = kind;
            action->battle()->stateFlags64.bits |= g_btlAction.survived;
            return true;
        }
    }
    return false;
}

/* Takes the damage off the target's HP and notes what the attacker drains. */
static void dealDamage(ActionOnTarget *action)
{
    const BtlUnitTargetStateA *target = &action->unit->targetStates[action->target];
    f32 drainRate;

    btlEffectGetHitFrame(g_btlAux);
    if (action->dead) {
        if (surviveBlow(action)) {
            if (action->ailmentsShown & (1 << BTL_AILMENT_DEATH)) {
                action->ailmentsShown = 0;
            }
            action->dead = false;
            action->hpDamage = target->hp;
            action->notSurvived = false;
        }
    } else if (action->hpDamage > 0 && action->hpDamage >= target->hp) {
        surviveBlow(action);
    }

    if (action->hpDamage > 0) {
        if (action->countsDamage) {
            action->hpDealt += target->hp < action->hpDamage ? target->hp : action->hpDamage;
        }
        drainRate = btlEntryGetHpDrainRate(action->attacker);
        if (drainRate > 0.0f) {
            action->hpDrained += (s32)((f32)action->hpDamage * drainRate);
        }
        changeTargetHp(action, action->target, -action->hpDamage);
        if (btlUnitTargetIsDefeated(action->owner, action->unit, action->target)) {
            action->dead = true;
            action->defeatKind = action->unit->cameraMode;
        }
    }
    if (action->mpDamage > 0) {
        if (action->countsDamage) {
            action->mpDealt += action->mpDamage;
        }
        drainRate = btlEntryGetMpDrainRate(action->attacker);
        if (drainRate > 0.0f) {
            action->mpDrained += (s32)((f32)action->mpDamage * drainRate);
        }
    }
}

/* Looks after the ways a target cannot fall. */
static void spareTarget(ActionOnTarget *action, const BtlCombatantEntryA *entry)
{
    if (action->battle()->markerMasks.bits & g_btlAction.targetHpUpdateBlockedMask) {
        action->dead = false;
    }
    if (entry->flags & (g_btlAction.entryUntargetable | g_btlAction.entryCannotFall)) {
        action->dead = false;
    }
    action->spared = false;
    if (gameFlagIsSet(GAME_FLAG_PARTY_SPARED) && action->dead && !(entry->flags & g_btlAction.entryEnemy)) {
        action->dead = false;
        action->spared = true;
    }
}

/* Whether the target is weak to the attack the attacker's current action makes. */
static bool targetIsWeak(const ActionOnTarget *action)
{
    u32 element = 0;
    s32 category = 0;

    btlCombatantGetSummaryValues(action->record(action->attacker)->action.listedId, &element, &category);
    return (btlGetAffinity(action->record(action->attacker)->action.listedId,
                           action->record(action->target)->action.listedId, element, category, -1) &
            BTL_AFFINITY_WEAK) != 0;
}

/* The skill lowers a resistance of its target. */
static void lowerResistance(const ActionOnTarget *action, BtlCombatantEntryA *entry, u32 legion, s32 deathDelay)
{
    s32 slot = btlDowngradeRandomResistance(entry);
    if (slot >= 0) {
        char name[64] = {0};
        getElementName(name, slot);
        btlQueueNamedHelpMessage(btlEffectGetDeathFrame(g_btlAux, legion) + deathDelay + action->motionDelay,
                                 action->unit, HELP_RESISTANCE_LOWERED, entry, name, 1);
    } else {
        queueHelp(action, btlEffectGetDeathFrame(g_btlAux, legion) + deathDelay, HELP_NO_RESISTANCE_LEFT);
    }
}

/* Gives the target back its own affinities, but for its weaknesses, and makes it weak to another element. */
static void moveWeakness(const ActionOnTarget *action, BtlCombatantEntryA *entry, u32 legion, s32 deathDelay)
{
    BtlUnitDataA *data = &entry->data;
    char name[64] = {0};
    s32 i;
    u8 slot;

    do {
        slot = randRange(7);
    } while (halfTable152TopIs2(data, slot));
    for (i = 0; i < 8; ++i) {
        data->values[i] = data->innateValues[i];
    }
    for (i = 0; i < 8; ++i) {
        if (halfTable152TopIs2(data, i)) {
            data->values[i] = 100;
        }
    }
    data->values[slot] = BTL_VALUE_WEAK;
    getElementName(name, slot);
    btlQueueNamedHelpMessage(btlEffectGetDeathFrame(g_btlAux, legion) + deathDelay + action->motionDelay, action->unit,
                             HELP_WEAKNESS_CHANGED, entry, name, 1);
    btlSlotSetStoreValue(action->target, BTL_PROPERTY_CHANGES_WEAKNESS,
                         btlGetStatMinimum(BTL_PROPERTY_CHANGES_WEAKNESS));
}

/* What an attack made for a target that is down does to one. */
static void hitDownTarget(const ActionOnTarget *action, s32 delay)
{
    BtlUnitA *unit = action->unit;

    if (!recordEntry(action, action->target)->data.motionState || action->summary.unk24 <= 0) {
        return;
    }
    s32 frame = btlEffectGetHitFrame(g_btlAux) + delay + action->motionDelay;
    if (action->skill != NULL) {
        btlReflectInitKind22(frame, unit, 51, action->skill->identity.id, unit->entry);
    } else {
        btlReflectInitKind23(frame, unit, 51, (s16)action->summary.base.equipmentId, unit->entry);
        if (gameFlagIsSet(187)) {
            gameFlagSetValue(185, 1, 1);
        }
    }
    action->record(action->target)->action.status |= BTL_ACTION_STATUS_HIT_DOWN;
}

/* Applies a hit that does something. */
static void landHit(ActionOnTarget *action, s32 *weakFrame)
{
    BtlUnitA *unit = action->unit;
    s32 target = action->target;
    s32 deathDelay = 0;

    if (action->hit == BTL_HIT && !action->summary.notAnswered) {
        if (action->summary.base.category == 0) {
            action->physicalHit = true;
            action->attackHit = true;
        } else if (action->summary.base.category == 1) {
            action->attackHit = true;
        }
    }
    s32 delay = getHitDelay(action);
    dealDamage(action);

    BtlCombatantEntryA *entry = action->find(target);
    spareTarget(action, entry);
    u32 legion = (entry->flags & g_btlAction.entryFlag100) != 0;
    const BtlEffectNameEntry *deathEffect =
        reinterpret_cast<const BtlEffectNameEntry *>(btlEffectFindPreferredName(g_btlAux, legion));
    if (deathEffect != NULL && deathEffect->primaryId == 4) {
        deathDelay = delay;
    }
    bool fromGuest = (action->find(action->attacker)->flags & g_btlAction.entryGuest) != 0;

    if (isPresent(action->aimedAt) && (entry->flags & g_btlAction.entryWeakened)) {
        action->skipsEffects();
        entry->flags &= ~g_btlAction.entryWeakened;
        entry->weakSlot = 0;
    }
    if (action->hit == BTL_HIT && !(entry->flags & g_btlAction.entryHitThisTurn) &&
        !(unit->flags & BTL_UNIT_NOT_COUNTED)) {
        btlAdjustPropertyClamped(target, BTL_STAT_ACTIONS_TAKEN, 1, 0);
        entry->flags |= g_btlAction.entryHitThisTurn;
    }
    if (action->battle()->encounterExclusions.minimumPercentApplied != 0 && *weakFrame == 0) {
        *weakFrame = delay;
    }

    s32 start = delay + action->motionDelay;
    s32 ailmentFrame = btlEffectGetAilmentFrame(g_btlAux) + start;
    s32 panelId = btlEffectGetPanelId(g_btlAux);
    s32 numberFrame = btlEffectGetNumberFrame(g_btlAux, 1) + start;
    s32 panelFrame = btlEffectGetPanelFrame(g_btlAux) + start;
    s32 hitFrame = btlEffectGetHitFrame(g_btlAux) + start;
    s32 deathFrame = btlEffectGetDeathFrame(g_btlAux, legion) + deathDelay + action->motionDelay;
    btlQueueHit(0, unit, action->record(action->attacker), action->record(target), action->critical, action->hpDamage,
                action->mpDamage, -1, unit->targetStates[target].hp, recordEntry(action, target)->data.maxHp,
                action->ailmentsShown, 0, action->dead, action->defeatKind, 1,
                action->hit == BTL_HIT_REPELLED ? 2 : 0, deathFrame, hitFrame, panelFrame, numberFrame, panelId,
                ailmentFrame, !fromGuest, 1, 0, action->notSurvived);
    btlAdjustPropertyClamped(target, BTL_STAT_DAMAGE_TAKEN, action->hpDamage, 0);
    if (action->mpDamage == 0) {
        clearTargetResult(action->owner, target, BTL_TARGET_AFFECTED);
        addTargetResult(action->owner, target, BTL_TARGET_WASTED);
    }
    if (action->ailments & (1 << BTL_AILMENT_DEATH)) {
        if (!btlUnitTargetIsDefeated(action->owner, unit, target) && action->dead &&
            action->summary.base.element != BTL_SLOT_LIGHT && action->summary.base.element != BTL_SLOT_DARK) {
            queueHelp(action, btlEffectGetDeathFrame(g_btlAux, legion) + deathDelay, HELP_INSTANT_KILL);
        }
        if (!btlUnitTargetIsDefeated(action->owner, unit, target) && !action->dead && action->spared &&
            !(unit->flags & BTL_UNIT_SPARED_SHOWN)) {
            queueHelp(action, btlEffectGetDeathFrame(g_btlAux, legion) + deathDelay, HELP_SPARED);
            unit->flags |= BTL_UNIT_SPARED_SHOWN;
        }
    }
    hitDownTarget(action, delay);

    BtlMainStateA *battle = action->battle();
    if (battle->stateFlags64.bits & (g_btlAction.aiMenuMask | g_btlAction.aiTargetMask)) {
        if (action->dead) {
            battle->stateFlags64.bits &= ~g_btlAction.aiTargetStands;
            action->battle()->stateFlags64.bits |= g_btlAction.aiTargetFell;
        } else {
            battle->stateFlags64.bits |= g_btlAction.aiTargetStands;
        }
    }
    if (action->skill != NULL && (action->skill->itemUse.flags & 0x20) && !action->dead) {
        lowerResistance(action, entry, legion, deathDelay);
    }
    bool weak = targetIsWeak(action);
    if (!action->dead && (action->critical == BTL_CRITICAL_WEAKNESS || weak) &&
        btlFindEntryValue(target, BTL_PROPERTY_CHANGES_WEAKNESS) > 0) {
        moveWeakness(action, entry, legion, deathDelay);
    }
    showUntil(unit, btlEffectGetHitFrame(g_btlAux) + start);

    if (action->dead) {
        s32 fallFrame = btlEffectGetDeathFrame(g_btlAux, legion);
        const BattleRosterRecordA *record = action->record(target);
        if (record != NULL) {
            fallFrame += record->action.delay + action->frame + start + 10;
        }
        extendFrames(action, target, fallFrame, 20, 20);
        changeTargetHp(action, target, -unit->targetStates[target].hp);
        action->frame += 15;
    } else if (action->record(target)->action.status & BTL_ACTION_STATUS_SHAKES) {
        s32 frames = (s32)(3.0f / (unit->flags & 0x100 ? 3.0f : 1.0f));
        frames = frames < 3 ? 3 : frames;
        extendFrames(action, target, action->frame, frames, frames);
        action->frame += frames;
    } else if (gameFlagIsSet(GAME_FLAG_PARTY_SPARED) && !(unit->flags & BTL_UNIT_SPARED_SHOWN) &&
               (action->hpDamage > 0 || action->mpDamage > 0) && entry != NULL &&
               !(entry->flags & g_btlAction.entryEnemy)) {
        queueHelp(action, btlEffectGetHitFrame(g_btlAux) + delay + 30, HELP_SPARED);
        unit->flags |= BTL_UNIT_SPARED_SHOWN;
    }
}

/* Property 40 answers the first hit its owner stands. */
static void answerHit(const ActionOnTarget *action)
{
    BtlCombatantEntryA *entry = action->find(action->target);
    s32 delay = btlEffectGetRepeatDelay(g_btlAux) * (action->order + action->index);

    if (entry != NULL && (entry->flags & g_btlAction.entryAnswersHit) &&
        !(entry->flags & g_btlAction.entryAnsweredHit) &&
        btlFindEntryValue(action->target, BTL_PROPERTY_ANSWERS_HIT) > 0) {
        btlReflectQueueParameterTargetWithFollowup(btlEffectGetHitFrame(g_btlAux) + delay + action->motionDelay,
                                                   action->unit, action->record(action->target), 3, 1, -1, -1);
        queueHelp(action, btlEffectGetHitFrame(g_btlAux) + delay, HELP_ANSWERED_HIT);
        entry->flags |= g_btlAction.entryAnsweredHit;
    }
}

/* Shows that the action did nothing to the target. */
static void showNoEffect(ActionOnTarget *action)
{
    s32 frame = btlEffectGetNumberFrame(g_btlAux, 0);
    if (frame >= 0) {
        if (action->skipsEffects()) {
            frame = 0;
        }
        frame += btlEffectGetRepeatDelay(g_btlAux) * (action->order + action->index) + action->motionDelay;
        btlReflectQueueTargetEntryAction(frame, 0, action->unit, action->record(action->target), 3, 0);
        showUntil(action->unit, frame);
    }
    action->critical = BTL_CRITICAL_NO_EFFECT;
    const BtlUnitDataA *attacker = btlFindEntryBlockByMemberId(action->battle(), action->attacker);
    if (attacker != NULL) {
        denyAttackerSmirk(action, attacker);
    }
    addTargetResult(action->owner, action->target, BTL_TARGET_MISSED);
}

/* Applies the hits until one defeats the target or does nothing at all. */
static void applyHits(ActionOnTarget *action, s32 hits, s32 *weakFrame)
{
    s32 firstCritical = action->critical;

    btlEntryBuildSummary(&action->summary, action->battle(), action->unit->entry);
    for (action->index = 0; action->index < hits; ++action->index) {
        if (action->index > 0 && action->critical == BTL_CRITICAL_HIT && firstCritical == BTL_CRITICAL_HIT) {
            /* Only the first hit of an action is critical. */
            action->critical = BTL_CRITICAL_NONE;
            action->rate = mathScaleByCategoryEnabled(action->attacker, 0, action->rate);
        }
        action->notSurvived = true;
        calculateHit(action, hits);

        if (action->hit == BTL_HIT_REPELLED || action->hit == BTL_HIT_DRAINED) {
            showNotEffect(action, action->index);
        } else if (action->hit == BTL_HIT_NULLED && isPresent(action->aimedAt)) {
            showBlocked(action);
        }

        /* Ailments come with the last hit. */
        action->lands = false;
        if (action->index == hits - 1 && action->ailments != 0) {
            action->ailmentsShown = action->ailments;
            action->lands = true;
        } else if (action->hpDamage >= 0 || action->mpDamage >= 0) {
            action->ailmentsShown = 0;
            action->lands = true;
        }
        if (action->dead) {
            action->ailmentsShown = 0;
            action->lands = true;
        }
        if (action->lands) {
            landHit(action, weakFrame);
        }

        action->hpHealed += action->hpHeal > 0 ? action->hpHeal : 0;
        action->mpHealed += action->mpHeal > 0 ? action->mpHeal : 0;
        if (action->dead) {
            break;
        }
        answerHit(action);
        s32 category = action->summary.base.category;
        bool hasOtherEffect = category == 4 || category == 7 || category == 9;
        if (!action->lands && action->hpHeal <= 0 && action->mpHeal <= 0 && !hasOtherEffect && action->cured == 0 &&
            action->ailments == 0 && !action->selfBlocked && action->hit != BTL_HIT_DRAINED &&
            action->hit != BTL_HIT_NULLED) {
            showNoEffect(action);
            break;
        }
    }
    if (firstCritical == BTL_CRITICAL_HIT && action->critical != BTL_CRITICAL_NO_EFFECT) {
        action->critical = firstCritical;
    }
}

/* ---- What follows the hits ---- */

static __inline void rollAttackerSmirk(const ActionOnTarget *action)
{
    if (btlRollSmirk(action->attacker, action->hit, action->critical)) {
        btlTargetMarkSmirk(action->battle(), action->attacker, 1);
    }
}

/* Gives the target what the hits restored. */
static void healTarget(ActionOnTarget *action)
{
    BtlUnitA *unit = action->unit;
    s32 delay = btlEffectGetRepeatDelay(g_btlAux) * action->order + action->motionDelay;
    s32 panelId = btlEffectGetPanelId(g_btlAux);
    s32 numberFrame = btlEffectGetNumberFrame(g_btlAux, 1) + delay;
    s32 panelFrame = btlEffectGetPanelFrame(g_btlAux) + delay;

    btlQueueHeal(0, unit, action->record(action->attacker), action->record(action->target), 0, action->hpHealed,
                 action->mpHealed, -1, action->cured, panelFrame, numberFrame, panelId, 0, 0, 1);
    if (action->hpHealed > 0) {
        changeTargetHp(action, action->target, action->hpHealed);
    }
    extendFrames(action, action->target, action->frame, 15, 20);
    showUntil(unit, btlEffectGetNumberFrame(g_btlAux, 1) + delay);
    action->frame += 15;
}

/* Whether a change of `steps` finds the stat at its limit already. -5 takes a raised stat back to 0. */
static __inline bool statIsAtLimit(s32 target, s32 stat, s32 steps)
{
    if (steps == -5) {
        return btlFindEntryValue(target, stat) <= 0;
    }
    s32 limit = steps > 0 ? btlGetStatMaximum(stat) : btlGetStatMinimum(stat);
    return limit == btlFindEntryValue(target, stat);
}

/* Whether every stat the skill changes is at its limit; false for a skill that changes none. */
static bool buffsAreWasted(const SkillDataRecordA *skill, s32 target)
{
    /* The stats in the order the game looks at them, and their places in the skill's record. */
    static const u8 stats[4] = {BTL_STAT_ATTACK, BTL_STAT_MAGIC, BTL_STAT_DEFENSE, BTL_STAT_ACCURACY};
    static const u8 places[4] = {1, 0, 2, 3};
    bool changesAny = false;

    for (s32 i = 0; i < 4; ++i) {
        s32 steps = skill->effectList.effects[places[i]];
        if (steps != 0) {
            if (!statIsAtLimit(target, stats[i], steps)) {
                return false;
            }
            changesAny = true;
        }
    }
    return changesAny;
}

/* Queues the buffs, debuffs and other changes of a skill that is more than an attack. */
static void changeStats(ActionOnTarget *action)
{
    const SkillDataRecordA *skill = action->skill;
    s32 target = action->target;

    if (!isPresent(target) || skill == NULL || action->hit == BTL_HIT_DRAINED || action->hit == BTL_HIT_NULLED) {
        return;
    }
    if (skill->sort.category != 4 && skill->effectList.effects[0] == 0 && skill->effectList.effects[1] == 0 &&
        skill->effectList.effects[2] == 0 && skill->effectList.effects[3] == 0 && !(skill->usability.flags & 2)) {
        return;
    }
    BtlCombatantEntryA *attacker = action->find(action->attacker);
    if (action->summary.needsSmirk &&
        (FUN_004c6b8c(attacker, action->skillId) || !(attacker->data.statusFlags & BTL_STATUS_SMIRK))) {
        btlUnitClearMatchingPairs(action->owner, target, BTL_TARGET_AFFECTED);
        return;
    }
    s32 start = action->frame + action->motionDelay;
    s32 panelId = btlEffectGetPanelId(g_btlAux);
    s32 followUpFrame = btlEffectGetPanelFrame(g_btlAux) + start;
    btlReflectQueueTargetWithFollowup(btlEffectGetPanelFrame(g_btlAux) + start, action->unit, action->skillId,
                                      action->record(target), followUpFrame, panelId);
    extendFrames(action, target, action->frame, 10, 15);

    BtlCombatantEntryA *entry = action->find(target);
    if (skill->sort.category != 4 && buffsAreWasted(skill, target)) {
        btlUnitClearMatchingPairs(action->owner, target, BTL_TARGET_AFFECTED);
        btlUnitAddTargetResult(action->owner, target, BTL_TARGET_WASTED);
        if (entry != NULL && (entry->flags & g_btlAction.entryGuest)) {
            btlUnitClearMatchingPairs(action->owner, target, BTL_TARGET_WASTED);
        }
    }
    const SkillEffectRecordA *effect = dataTable11FindById(action->skillId);
    if (effect != NULL && (effect->flags & 2) && entry != NULL && (entry->flags & g_btlAction.entryGuest)) {
        btlUnitClearMatchingPairs(action->owner, target, BTL_TARGET_AFFECTED);
    }
    if (attacker->flags & g_btlAction.entryGuest) {
        btlReflectCreateKind41(0, action->unit, 1);
    }
    showUntil(action->unit, btlEffectGetPanelFrame(g_btlAux) + start);
    action->frame += 10;
}

/* Gives the attacker its share of the damage. */
static void healAttacker(ActionOnTarget *action, s32 frame)
{
    BtlUnitA *unit = action->unit;
    s32 delay = 10;

    if ((action->hpDrained <= 0 && action->mpDrained <= 0) || !action->countsDamage) {
        return;
    }
    s32 hp = action->hpDrained > 0 ? action->hpDrained : -1;
    s32 mp = action->mpDrained > 0 ? action->mpDrained : -1;
    if (action->skipsEffects()) {
        delay = 0;
    }
    if (action->record(action->attacker)->action.combatantIndex >= 0 &&
        (recordEntry(action, action->attacker)->data.statusFlags & BTL_STATUS_HEALS_ONE)) {
        hp = hp > 1 ? 1 : hp;
        mp = mp > 1 ? 1 : mp;
    }
    delay += action->motionDelay;
    s32 panelId = btlEffectGetPanelId(g_btlAux) + delay;
    s32 numberFrame = btlEffectGetNumberFrame(g_btlAux, 1) + delay;
    s32 panelFrame = btlEffectGetPanelFrame(g_btlAux) + delay;
    btlQueueHeal(action->frame + delay, unit, action->record(action->attacker), action->record(action->attacker), 2, hp,
                 mp, -1, 0, panelFrame, numberFrame, panelId, 0, 0, 1);
    if (hp > 0) {
        changeTargetHp(action, action->attacker, hp);
    }
    extendFrames(action, action->attacker, frame + 5, 15, 20);
    showUntil(unit, btlEffectGetNumberFrame(g_btlAux, 1) + delay);
}

/* Queues a skill `id` answers the action with. */
static void queueAnswer(const ActionOnTarget *action, s32 kind, s32 id, u32 skillId)
{
    BtlPendingCommand command;
    command.kind = kind;
    command.unitIndex = action->record(id)->action.combatantIndex;
    command.first = action->record(action->attacker)->action.combatantIndex;
    command.second = skillId;
    btlAppendPendingCommand(action->battle(), command);
}

static __inline bool canAnswer(const ActionOnTarget *action, s32 id)
{
    return !(action->find(id)->data.statusFlags & BTL_STATUS_CANNOT_ANSWER);
}

/* Queues the target's counter, then what its allies add. */
static void queueCounters(const ActionOnTarget *action)
{
    u32 skillId;

    if (!action->attackerIsDefeated() && !valueRangeSameSide(action->attacker, action->target) &&
        canAnswer(action, action->target)) {
        skillId = btlRollPassiveSkill(action->target);
        if (skillId != 0) {
            queueAnswer(action, BTL_COMMAND_COUNTER, action->target, skillId);
        }
    }
    if (action->attackerIsDefeated() || valueRangeSameSide(action->attacker, action->target)) {
        return;
    }
    for (s32 i = 0; i < BTL_ENTRY_COUNT; ++i) {
        u32 status = action->record(i)->action.status;
        if ((status & 1) && (status & 0x80) && i != action->target && valueRangeSameSide(i, action->target) &&
            canAnswer(action, i)) {
            skillId = btlRollFollowUpSkill(i);
            if (skillId != 0) {
                queueAnswer(action, BTL_COMMAND_COUNTER, i, skillId);
            }
        }
    }
}

/* What else answers the action: to a normal attack once an action, to a hit on a weakness once. */
static void queueOtherAnswers(const ActionOnTarget *action)
{
    if (!action->dead && action->attackHit && action->unit->mode == 0 && !(action->unit->flags & BTL_UNIT_ANSWERED)) {
        if (!action->attackerIsDefeated() && canAnswer(action, action->target)) {
            u32 skillId = btlGetAttackAnswerSkill(action->target);
            if (skillId != 0) {
                queueAnswer(action, BTL_COMMAND_ANSWER_ATTACK, action->target, skillId);
            }
        }
        action->unit->flags |= BTL_UNIT_ANSWERED;
    }
    bool weak = targetIsWeak(action);
    if (!action->dead && action->lands && (action->critical == BTL_CRITICAL_WEAKNESS || weak) &&
        !action->attackerIsDefeated()) {
        action->find(action->target);
        if (btlHasWeaknessAnswer(action->target) &&
            btlFindEntryValue(action->target, BTL_PROPERTY_WEAKNESS_ANSWERED) <= 0) {
            queueAnswer(action, BTL_COMMAND_ANSWER_WEAKNESS, action->target, SKILL_ANSWERS_WEAKNESS);
            btlAdjustPropertyClamped(action->target, BTL_PROPERTY_WEAKNESS_ANSWERED, 1, 0);
        }
    }
}

/* The fall of the target, the battle's outcome and its script. */
static void defeatTarget(const ActionOnTarget *action)
{
    BtlMainStateA *battle;
    s32 target = action->target;

    battleApplyInteractionSelection(action->owner, reinterpret_cast<BattleInteractionSelections *>(action->unit),
                                    target, btlEffectGetDeathFrame(g_btlAux, 0), 0);
    if (recordEntry(action, target)->flags & g_btlAction.entryEnemy) {
        battle = action->battle();
        if (battle->commandFilter.unk00E4 == 1 && action->hit != BTL_HIT_REPELLED) {
            battle->commandFilter.mode = 13;
        }
        battle = action->battle();
        if (battle->commandFilter.unk00E4 == 2 && action->ailmentsShown == 0) {
            battle->commandFilter.mode = 13;
        }
    }
    /* The trigger waits for the last of several enemies of the kind. */
    if (btlEventSelectDefeatTrigger(g_btlEvent.event, action->record(target), 1) &&
        (!btlHasDuplicateEnemyDemonId(action->battle(), action->record(target)) ||
         FUN_003f0254(action->battle(), action->record(target)))) {
        btlEventSelectDefeatTrigger(g_btlEvent.event, action->record(target), 0);
    } else if (recordEntry(action, target)->flags & g_btlAction.entryEnemy) {
        action->unit->enemyFell = 1;
    }
}

/* Notes what the action costs in press turns. Only what happens between the two sides counts. */
static void noteTurnResult(const ActionOnTarget *action)
{
    s32 result;

    switch (action->hit) {
    case BTL_HIT:
        switch (action->critical) {
        case BTL_CRITICAL_NONE:
        case BTL_CRITICAL_RESISTED:
            raiseTurnResult(action->unit, BTL_TURN_NORMAL);
            return;
        case BTL_CRITICAL_HIT:
            result = BTL_TURN_CRITICAL;
            break;
        case BTL_CRITICAL_WEAKNESS:
            result = BTL_TURN_WEAKNESS;
            break;
        case BTL_CRITICAL_NO_EFFECT:
            raiseTurnResult(action->unit, BTL_TURN_NO_EFFECT);
            return;
        default:
            return;
        }
        break;
    case BTL_HIT_REPELLED:
        result = BTL_TURN_REPELLED;
        break;
    case BTL_HIT_DRAINED:
        result = BTL_TURN_DRAINED;
        break;
    case BTL_HIT_NULLED:
        result = BTL_TURN_NULLED;
        break;
    default:
        return;
    }
    raiseTurnResult(action->unit, valueRangeSameSide(action->attacker, action->aimedAt) ? BTL_TURN_NORMAL : result);
}

extern "C" {

/* Applies an action to one of its targets. `hit` is btlRollHit's result (up to BTL_HIT_NULLED), `hits` how often the
 * action strikes and `order` the target's place among the action's targets. `*weakFrame` receives the frame of the
 * first hit after an affinity was raised to its minimum. The changes are queued for the display from `frame` on. */
void btlActionApplyToTarget(BtlMainGlobalsA *owner, BtlUnitA *unit, s32 hit, u32 skillId, s32 equipmentId, s32 itemId,
                            s32 attackerId, s32 targetId, s32 hits, s32 frame, s32 order, s32 *weakFrame, f32 rate)
{
    ActionOnTarget action;

    action.owner = owner;
    action.unit = unit;
    action.skillId = skillId;
    action.equipmentId = equipmentId;
    action.itemId = itemId;
    action.attacker = attackerId;
    action.aimedAt = targetId;
    action.target = targetId;
    action.order = order;
    action.hit = hit;
    action.frame = frame;
    action.wasRepelled = false;
    action.selfBlocked = false;
    action.lands = true;
    action.dead = false;
    action.ailmentsShown = 0;
    action.countsDamage = true;
    action.hpDealt = action.mpDealt = 0;
    action.hpHealed = action.mpHealed = 0;
    action.hpDrained = action.mpDrained = 0;
    action.physicalHit = false;
    action.attackHit = false;

    action.skill = skillDataFindById(skillId);
    action.motionDelay = getMotionDelay(owner, unit);
    action.defeatKind = unit->cameraMode;

    /* The rolls against the target the action was aimed at. */
    action.rate = btlGetAffinityRate(attackerId, targetId) * rate;
    action.ailments = btlRollAilments(skillId, itemId, attackerId, targetId);
    action.cured = btlGetCurableAilmentMaskForTarget(skillId, itemId, attackerId, targetId);
    action.critical = btlRollCritical(skillId, equipmentId, itemId, attackerId, targetId, 0, 0);
    if (action.critical == BTL_CRITICAL_HIT) {
        action.rate = mathScaleByCategoryEnabled(attackerId, 1, action.rate);
    } else if (action.critical == BTL_CRITICAL_WEAKNESS) {
        action.rate = mathScaleByCategory(attackerId, action.rate);
    }
    if (unit->mode == 4) {
        const Table04ExtraRecord *passive = dataTable41FindById(unit->parameter);
        if (passive != NULL && passive->counter.damagePercent != 0) {
            action.rate *= (f32)passive->counter.damagePercent * 0.01f;
        }
    }

    hits = answerAffinity(&action, hits);
    if (unit->targetStates[action.target].startFrame > action.frame) {
        action.frame = unit->targetStates[action.target].startFrame;
    }
    applyHits(&action, hits, weakFrame);

    if (action.critical == BTL_CRITICAL_HIT || action.critical == BTL_CRITICAL_WEAKNESS) {
        rollAttackerSmirk(&action);
    }
    if (action.battle()->markerMasks.bits & g_btlAction.alwaysSmirk) {
        rollAttackerSmirk(&action);
    }
    /* A finishing skill that did not find the ailment it needs. */
    if (action.critical != BTL_CRITICAL_FINISHES && action.skill != NULL && action.skill->hpEffect.defeats) {
        btlUnitClearMatchingPairs(owner, action.target, BTL_TARGET_AFFECTED);
    }
    unit->hpDealt += action.hpDealt;
    unit->mpDealt += action.mpDealt;

    s32 hitsEnd = action.frame;
    if (!action.dead) {
        if (action.hpHealed > 0 || action.mpHealed > 0 || action.cured != 0) {
            healTarget(&action);
        }
        changeStats(&action);
    }
    healAttacker(&action, hitsEnd);
    if (!action.dead && action.physicalHit && unit->mode == 0) {
        queueCounters(&action);
    }
    queueOtherAnswers(&action);
    if (isPresent(action.target)) {
        battleRecordUnitMaskHistoryEvents(action.target);
    }
    if (action.dead) {
        defeatTarget(&action);
    }
    if (btlStateHasSelectionGateFlag(action.battle())) {
        for (s32 i = 0; i < BTL_UNIT_TARGET_PAIR_COUNT; ++i) {
            unit->pairs[i].entry = -1;
            unit->pairs[i].value = 0;
        }
    }
    if ((action.battle()->stateFlags64.bits & g_btlAction.survived) && gameFlagIsSet(186)) {
        gameFlagSetValue(184, 1, 1);
    }
    noteTurnResult(&action);
}

} /* extern "C" */
