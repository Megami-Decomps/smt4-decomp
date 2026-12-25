/* NON_MATCHING: the steps, calls and memory agree with retail (tests/behaviour/smt4/btlActionApplyToTarget.py); it is one
 * function of 0x23e0 bytes in retail, whose locals this file keeps together in a struct. */
#include "battle/BtlActionResolve.h"

#define KEY_REPELLED 0x010001CD
#define KEY_DRAINED 0x010001CE
#define KEY_BLOCKED 0x010001EA

#define HELP_INSTANT_KILL 32
#define HELP_WAS_HIT 34
#define HELP_WAS_REPELLED 35

#define BTL_STAT_BARRIER 28             /* positive: attacks do no HP damage */

#define BTL_ENTRY_FLAG_HIT_THIS_TURN (1ULL << 32)
#define BTL_BATTLE_ENEMIES_TAKE_ONE 0x80000
#define BTL_BATTLE_SURVIVED (2ULL << 32)
#define BTL_EDITOR_KEEPS_HP 4
#define BTL_EDITOR_MAXIMUM_DAMAGE 0x20
#define BTL_ACTION_STATUS_SHAKES 0x400  /* the combatant shows on screen: its model reacts */
#define BTL_STATUS_CANNOT_ANSWER 0x1C0

#define MAXIMUM_DAMAGE 99999

/* One action on one target. */
struct ActionOnTarget {
    BtlMainState **state;
    BtlUnit *unit;
    const SkillDataRecord *skill;
    u32 skillId;
    s32 equipmentId;
    s32 itemId;
    s32 attacker;
    s32 aimedAt;         /* the target the action was aimed at */
    s32 target;          /* the one it lands on: the attacker when repelled */
    s32 order;           /* the target's place among the action's targets */
    s32 hit;             /* BtlHitResult, up to BTL_HIT_NULLED */
    s32 critical;        /* BtlCriticalResult */
    s32 frame;
    f32 rate;
    u32 ailments;
    u32 cured;
    bool wasRepelled;    /* the target's repelling came from what BTL_ENTRY_FLAG_REPELLED marks */
    bool selfBlocked;    /* a repelled attack its own user blocks */

    /* The hit being applied. */
    s32 index;
    BattleEntrySummary summary;
    s32 hpDamage, mpDamage, hpHeal, mpHeal;   /* -1: none */
    u32 ailmentsShown;
    bool dead;
    bool notSurvived;

    /* The whole action. */
    bool countsDamage;
    s32 hpDealt, mpDealt, hpHealed, mpHealed, hpDrained, mpDrained;
    u32 defeatKind;
    bool physicalHit;

    BtlMainState *battle() const { return *state; }
    BtlActionRecord *record(s32 id) const { return &(*state)->actions[id]; }
    bool skipsEffects() const { return btlScriptUnitIsIncapacitated(*state) != 0; }
};

static __inline bool isPresent(s32 listedId)
{
    return listedId < BTL_ENTRY_COUNT;
}

/* The entry a listed id stands for, by the way of its action record. */
static __inline BtlEntry *recordEntry(const ActionOnTarget *action, s32 listedId)
{
    return &action->battle()->entries[action->record(listedId)->participant.combatantIndex];
}

static __inline void extendFrames(const ActionOnTarget *action, s32 id, s32 frame, s32 start, s32 end)
{
    frameRangeExtend(action->state, action->unit, id, frame, start, end);
}

static __inline void showUntil(BtlUnit *unit, s32 frame)
{
    unit->lastFrame = unit->lastFrame >= frame ? unit->lastFrame : frame;
}

static __inline void queueKey(s32 frame, u32 key)
{
    btlQueueKeyedScalarReflectAction(frame, 0, key, 0, 1, 0, 0);
}

/* btlUnitAddTargetResult and btlUnitClearMatchingPairs, which retail inlines in two of their places. */
static __inline void addTargetResult(BtlMainState **state, s32 target, s32 result)
{
    BtlUnit *unit = btlUnitGet(state);
    for (s32 i = 0; i < BTL_UNIT_TARGET_PAIR_COUNT; ++i) {
        if (unit->pairs[i].entry < 0 && unit->pairs[i].value == 0) {
            unit->pairs[i].entry = target;
            unit->pairs[i].value = result;
            return;
        }
    }
}

static __inline void clearTargetResult(BtlMainState **state, s32 target, s32 result)
{
    BtlUnit *unit = btlUnitGet(state);
    for (s32 i = 0; i < BTL_UNIT_TARGET_PAIR_COUNT; ++i) {
        if (unit->pairs[i].entry == target && unit->pairs[i].value == result) {
            unit->pairs[i].entry = -1;
            unit->pairs[i].value = 0;
        }
    }
}

/* btlUnitChangeTargetHp for a loss, inlined in the same way. */
static __inline void takeTargetHp(const ActionOnTarget *action, s32 amount)
{
    if (!(action->battle()->editorControl.flags & BTL_EDITOR_KEEPS_HP)) {
        s32 left = action->unit->targetStates[action->target].hp - amount;
        action->unit->targetStates[action->target].hp = left < 0 ? 0 : left;
    }
}

static __inline void raiseTurnResult(BtlUnit *unit, s32 result)
{
    unit->turnResult = unit->turnResult >= result ? unit->turnResult : result;
}

/* ---- The affinity's answer: repelled, drained or nulled ---- */

/* The target that stopped the attack may smirk for it; the attacker loses its smirk. */
static void settleSmirks(const ActionOnTarget *action)
{
    if (btlRollSmirk(action->target, action->hit, action->critical)) {
        btlTargetMarkSmirk(action->battle(), action->target, 1);
    }
    btlTargetMarkSmirk(action->battle(), action->attacker, 0);
}

/* Shows a repelled or drained attack on the target it was aimed at. */
static void showNotEffect(const ActionOnTarget *action, s32 index)
{
    if (!isPresent(action->aimedAt)) {
        return;
    }
    if (btlEffectGetNotEffectFrame(g_btlAux) >= 0) {
        s32 option = action->record(action->aimedAt)->status & BTL_ACTION_STATUS_SHAKES ? 0 : 2;
        s32 delay = btlEffectGetRepeatDelay(g_btlAux) * (action->order + index);
        btlReflectInitKind9(btlEffectGetNotEffectFrame(g_btlAux) + delay, action->unit, action->record(action->aimedAt),
                            action->hit == BTL_HIT_REPELLED ? 0 : 1, option);
        if (action->hit == BTL_HIT_REPELLED && action->wasRepelled) {
            btlQueueHelpMessage(btlEffectGetNotEffectFrame(g_btlAux) + delay, action->unit, 0, HELP_WAS_REPELLED, 1);
        }
    } else {
        queueKey(0, action->hit == BTL_HIT_REPELLED ? KEY_REPELLED : KEY_DRAINED);
    }
}

/* Shows that `id` blocked the attack. */
static void showBlocked(const ActionOnTarget *action, s32 id)
{
    s32 frame = btlEffectGetNumberFrame(g_btlAux, 1);
    frame += btlEffectGetRepeatDelay(g_btlAux) * (action->order + action->index);
    btlAdjustPropertyClamped(id, BTL_STAT_HITS_BLOCKED, 1, 0);
    btlReflectQueueTargetEntryAction(frame, 0, action->unit, action->record(id), 4);
    if (action->skipsEffects()) {
        queueKey(frame, KEY_BLOCKED);
    }
}

/* Turns the action on its user. */
static void repel(ActionOnTarget *action)
{
    u8 pierced = 0;

    action->wasRepelled =
        (btlMainFindEntryByListedId(action->battle(), action->target)->flags & BTL_ENTRY_FLAG_REPELLED) != 0;
    settleSmirks(action);
    extendFrames(action, action->target, action->frame, 15, 30);
    action->frame += 13;
    action->target = action->attacker;
    action->countsDamage = false;

    s32 hit = btlRollHit(action->skillId, action->equipmentId, action->unit->data->actionKind, action->attacker,
                         action->attacker, 0, 0, &pierced);
    if (action->skill != NULL && (action->skill->attackProperties.element == BTL_SLOT_LIGHT ||
                                  action->skill->attackProperties.element == BTL_SLOT_DARK) &&
        (hit == BTL_HIT_REPELLED || hit == BTL_HIT_DRAINED || hit == BTL_HIT_NULLED)) {
        action->selfBlocked = true;
    }
    action->ailments = btlRollAilments(action->skillId, action->equipmentId, action->itemId, action->rate,
                                       action->attacker, action->attacker, 0);
    if (action->critical == BTL_CRITICAL_HIT) {
        action->rate = mathScaleThreeHalves(action->attacker, 0, action->rate);
    }
    action->critical = BTL_CRITICAL_NONE;
    btlUnitAddTargetResult(action->state, action->target, BTL_TARGET_AFFECTED);
}

/* What becomes of the action before any of its hits land; returns how many of them do. */
static s32 answerAffinity(ActionOnTarget *action, s32 hits)
{
    const SkillEffectRecord *effect;

    switch (action->hit) {
    case BTL_HIT_REPELLED:
        repel(action);
        hits = 1;
        break;
    case BTL_HIT_DRAINED:
        settleSmirks(action);
        extendFrames(action, action->target, action->frame, 15, 30);
        action->frame += 13;
        action->ailments = 0;
        action->countsDamage = false;
        hits = 1;
        break;
    case BTL_HIT_NULLED:
        settleSmirks(action);
        action->ailments = 0;
        action->countsDamage = false;
        hits = 1;
        break;
    default:
        effect = dataTable11Sub2GetRecord(action->skillId);
        if (effect != NULL && (!(effect->flags & 4) || action->cured != 0)) {
            btlUnitAddTargetResult(action->state, action->target, BTL_TARGET_AFFECTED);
        }
        break;
    }
    if (isPresent(action->target) && (recordEntry(action, action->target)->flags & BTL_ENTRY_FLAG_BLOCKED)) {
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
    const BtlActionRecord *record = action->record(action->target);
    if (record->participant.combatantIndex >= 0 &&
        (recordEntry(action, action->target)->data.statusFlags & BTL_STATUS_HEALS_ONE) && heal > 1) {
        heal = 1;
    }
    return heal;
}

/* What the hit does to the target's HP and MP. */
static void calculateHit(ActionOnTarget *action, s32 hits)
{
    BtlMainState *battle;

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
    battle = action->battle();
    if (battle->battleFlags & BTL_BATTLE_ENEMIES_TAKE_ONE) {
        if (action->record(action->target)->participant.combatantIndex >= 0 &&
            (recordEntry(action, action->target)->flags & BTL_ENTRY_FLAG_ENEMY)) {
            action->hpDamage = replaceAmount(action->hpDamage, 1);
            action->mpDamage = replaceAmount(action->mpDamage, 1);
        }
    } else {
        s32 amount = battle->editorControl.flags & BTL_EDITOR_MAXIMUM_DAMAGE ? MAXIMUM_DAMAGE
                                                                            : battle->debugControl.damageControl;
        if (amount != 0) {
            action->hpDamage = replaceAmount(action->hpDamage, amount);
            action->hpHeal = replaceAmount(action->hpHeal, amount);
            action->mpDamage = replaceAmount(action->mpDamage, amount);
            action->mpHeal = replaceAmount(action->mpHeal, amount);
        }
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
    } else if (action->hpDamage > 0 && battleGetEntryHalfword(action->target, BTL_STAT_BARRIER) > 0) {
        action->hpDamage = 0;
    }
}

/* The frame at which the hit starts. */
static s32 getHitDelay(const ActionOnTarget *action)
{
    s32 delay = btlEffectGetRepeatDelay(g_btlAux) * (action->order + action->index);
    if (action->unit->delaysTargets == 1) {
        delay = btlEffectGetRepeatDelay(g_btlAux) + action->record(action->target)->pendingValue;
    }
    return action->skipsEffects() ? 0 : delay;
}

/* Lets a passive skill save the target from the blow that would defeat it; it works once an action. */
static bool surviveBlow(const ActionOnTarget *action)
{
    BtlEntry *entry = recordEntry(action, action->target);

    if (entry->survivalSkill == 0) {
        s32 kind = btlSelectSurvivalSkill(action->target);
        if (kind > 0) {
            entry->survivalSkill = kind;
            action->battle()->battleMask |= BTL_BATTLE_SURVIVED;
            return true;
        }
    }
    return false;
}

/* Takes the damage off the target's HP and notes what the attacker drains. */
static void dealDamage(ActionOnTarget *action)
{
    BtlUnitTargetState *target = &action->unit->targetStates[action->target];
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
        takeTargetHp(action, action->hpDamage);
        if (btlUnitTargetIsDefeated(action->state, action->unit, action->target)) {
            action->dead = true;
            action->defeatKind = action->unit->effectKind;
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
    if (action->battle()->editorControl.flags & BTL_EDITOR_KEEPS_HP) {
        action->dead = false;
    }
}

/* When the parts of a hit show. */
struct HitFrames {
    s32 ailment, panelId, number, panel, hit, death;
};

static __inline HitFrames getHitFrames(s32 delay, s32 deathDelay, u32 legion)
{
    HitFrames frames;
    frames.ailment = btlEffectGetAilmentFrame(g_btlAux) + delay;
    frames.panelId = btlEffectGetPanelId(g_btlAux);
    frames.number = btlEffectGetNumberFrame(g_btlAux, 1) + delay;
    frames.panel = btlEffectGetPanelFrame(g_btlAux) + delay;
    frames.hit = btlEffectGetHitFrame(g_btlAux) + delay;
    frames.death = btlEffectGetDeathFrame(g_btlAux, legion) + deathDelay;
    return frames;
}

/* In a quest that asks for it, the guest takes a share of the damage the hero does. */
static void hurtGuest(const ActionOnTarget *action, s32 delay, s32 deathDelay)
{
    u32 percent = questGetCurrentRecordValue6();
    if (percent == 0) {
        return;
    }
    u32 damage = action->hpDamage * percent / 100;
    BtlEntry *guest = btlMainFindActiveEntry(action->battle());
    if (guest == NULL) {
        return;
    }
    BtlActionRecord *record = action->record(guest->ids[0]);
    HitFrames frames = getHitFrames(delay, deathDelay, 0);
    btlQueueHit(0, action->unit, record, 0, damage, -1, -1, action->unit->targetStates[record->memberId].hp,
                guest->data.maxHp, 0, 0, 0, 0, 1, 0, frames.death, frames.hit, frames.panel, frames.number,
                frames.panelId, frames.ailment, 0, 1, 0, 1);
}

/* Applies a hit that does something. */
static void landHit(ActionOnTarget *action, s32 *weakFrame)
{
    BtlUnit *unit = action->unit;
    s32 target = action->target;
    s32 deathDelay = 0;
    u32 legion = 0;

    if (action->hit == BTL_HIT && action->summary.category == 0) {
        action->physicalHit = true;
    }
    s32 delay = getHitDelay(action);
    dealDamage(action);

    BtlEntry *entry = btlMainFindEntryByListedId(action->battle(), target);
    if (entry != NULL) {
        if (entry->flags & 0x400000) {
            action->dead = false;
        }
        legion = (entry->flags & 0x100) != 0;
    }
    const BtlDeathEffectEntry *deathEffect =
        reinterpret_cast<const BtlDeathEffectEntry *>(btlEffectFindNamedEntry(g_btlAux, legion));
    if (deathEffect != NULL && deathEffect->primaryId == 4) {
        deathDelay = delay;
    }
    bool fromGuest = (btlMainFindEntryByListedId(action->battle(), action->attacker)->flags & BTL_ENTRY_FLAG_GUEST) != 0;

    if (isPresent(action->aimedAt) && (entry->flags & BTL_ENTRY_FLAG_WAS_HIT)) {
        if (!action->skipsEffects()) {
            btlAdjustPropertyClamped(target, BTL_STAT_HITS_BLOCKED, 1, 0);
            s32 option = action->record(target)->status & BTL_ACTION_STATUS_SHAKES ? 0 : 2;
            btlReflectInitKind9(btlEffectGetHitFrame(g_btlAux) + delay + 5, unit, action->record(target), 10, option);
            btlQueueHelpMessage(btlEffectGetHitFrame(g_btlAux) + delay + 10, unit, 0, HELP_WAS_HIT, 0);
        }
        entry->flagMask &= ~(u64)BTL_ENTRY_FLAG_WAS_HIT;
        entry->forcedSlot = 0;
    }
    if (action->hit == BTL_HIT && !(entry->flagMask & BTL_ENTRY_FLAG_HIT_THIS_TURN) && !(unit->flags & 0x200)) {
        btlAdjustPropertyClamped(target, BTL_STAT_ACTIONS_TAKEN, 1, 0);
        entry->flagMask |= BTL_ENTRY_FLAG_HIT_THIS_TURN;
    }
    if (action->battle()->affinity.minimumPercentApplied != 0 && *weakFrame == 0) {
        *weakFrame = delay;
    }

    HitFrames frames = getHitFrames(delay, deathDelay, legion);
    btlQueueHit(0, unit, action->record(target), action->critical, action->hpDamage, action->mpDamage, -1,
                unit->targetStates[target].hp, recordEntry(action, target)->data.maxHp, action->ailmentsShown, 0,
                action->dead, action->defeatKind, 1, action->hit == BTL_HIT_REPELLED ? 2 : 0, frames.death, frames.hit,
                frames.panel, frames.number, frames.panelId, frames.ailment, !fromGuest, 1, 0, action->notSurvived);
    btlAdjustPropertyClamped(target, BTL_STAT_DAMAGE_TAKEN, action->hpDamage, 0);
    if (action->mpDamage == 0) {
        clearTargetResult(action->state, target, BTL_TARGET_AFFECTED);
        addTargetResult(action->state, target, BTL_TARGET_WASTED);
    }
    if ((action->ailments & (1 << BTL_AILMENT_DEATH)) &&
        !btlUnitTargetIsDefeated(action->state, unit, target) && action->dead &&
        action->summary.element != BTL_SLOT_LIGHT && action->summary.element != BTL_SLOT_DARK) {
        btlQueueHelpMessage(btlEffectGetDeathFrame(g_btlAux, legion) + deathDelay, unit, 0, HELP_INSTANT_KILL, 1);
    }
    showUntil(unit, btlEffectGetHitFrame(g_btlAux) + delay);
    if (entry != NULL && (entry->flags & BTL_ENTRY_FLAG_PLAYER) && action->hpDamage > 0) {
        hurtGuest(action, delay, deathDelay);
    }

    if (!action->dead) {
        if (action->record(target)->status & BTL_ACTION_STATUS_SHAKES) {
            s32 frames = (s32)(3.0f / (unit->flags & 0x100 ? 3.0f : 1.0f));
            frames = frames < 3 ? 3 : frames;
            extendFrames(action, target, action->frame, frames, frames);
            action->frame += frames;
        }
    } else {
        s32 fallFrame = btlEffectGetDeathFrame(g_btlAux, legion);
        const BtlActionRecord *record = action->record(target);
        if (record != NULL) {
            fallFrame += record->pendingValue + action->frame + delay + 10;
        }
        extendFrames(action, target, fallFrame, 20, 20);
        takeTargetHp(action, unit->targetStates[target].hp);
        action->frame += 15;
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
        frame += btlEffectGetRepeatDelay(g_btlAux) * (action->order + action->index);
        btlReflectQueueTargetEntryAction(frame, 0, action->unit, action->record(action->target), 3);
        showUntil(action->unit, frame);
    }
    action->critical = BTL_CRITICAL_NO_EFFECT;
    btlTargetMarkSmirk(action->battle(), action->attacker, 0);
    addTargetResult(action->state, action->target, BTL_TARGET_MISSED);
}

/* Applies the hits until one defeats the target or does nothing at all. */
static void applyHits(ActionOnTarget *action, s32 hits, s32 *weakFrame)
{
    s32 firstCritical = action->critical;

    for (action->index = 0; action->index < hits; ++action->index) {
        if (action->index > 0 && action->critical == BTL_CRITICAL_HIT && firstCritical == BTL_CRITICAL_HIT) {
            /* Only the first hit of an action is critical. */
            action->critical = BTL_CRITICAL_NONE;
            action->rate = mathScaleThreeHalves(action->attacker, 0, action->rate);
        }
        action->notSurvived = true;
        btlEntryBuildSummary(&action->summary, action->battle(), action->unit->entry);
        calculateHit(action, hits);

        if (action->hit == BTL_HIT_REPELLED || action->hit == BTL_HIT_DRAINED) {
            showNotEffect(action, action->index);
        } else if (action->hit == BTL_HIT_NULLED && isPresent(action->aimedAt)) {
            showBlocked(action, action->aimedAt);
        }
        if (action->selfBlocked && isPresent(action->aimedAt)) {
            showBlocked(action, action->target);
        }

        /* Ailments come with the last hit. */
        bool lands = false;
        if (action->index == hits - 1 && action->ailments != 0) {
            action->ailmentsShown = action->ailments;
            lands = true;
        } else if (action->hpDamage >= 0 || action->mpDamage >= 0) {
            action->ailmentsShown = 0;
            lands = true;
        }
        if (action->dead) {
            action->ailmentsShown = 0;
            lands = true;
        }
        if (lands) {
            landHit(action, weakFrame);
        }

        action->hpHealed += action->hpHeal > 0 ? action->hpHeal : 0;
        action->mpHealed += action->mpHeal > 0 ? action->mpHeal : 0;
        if (action->dead) {
            break;
        }
        s32 category = action->summary.category;
        bool hasOtherEffect = category == 4 || category == 7 || category == 9;
        if (!lands && action->hpHeal <= 0 && action->mpHeal <= 0 && !hasOtherEffect && action->cured == 0 &&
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
    BtlUnit *unit = action->unit;
    s32 delay = btlEffectGetRepeatDelay(g_btlAux) * action->order;
    s32 panelId = btlEffectGetPanelId(g_btlAux);
    s32 numberFrame = btlEffectGetNumberFrame(g_btlAux, 1) + delay;
    s32 panelFrame = btlEffectGetPanelFrame(g_btlAux) + delay;

    btlQueueHeal(0, unit, action->record(action->target), 0, action->hpHealed, action->mpHealed, -1, action->cured,
                 panelFrame, numberFrame, panelId, 0, 0);
    if (action->hpHealed > 0) {
        btlUnitChangeTargetHp(action->state, unit, action->target, action->hpHealed);
    }
    extendFrames(action, action->target, action->frame, 15, 20);
    showUntil(unit, btlEffectGetNumberFrame(g_btlAux, 1) + delay);
    action->frame += 15;
}

/* Whether a change of `steps` finds the stat at its limit already. */
static __inline bool statIsAtLimit(s32 target, s32 stat, s32 steps)
{
    s32 limit = steps > 0 ? (s32)btlGetStatMaximum(stat) : btlGetStatMinimum(stat);
    return limit == battleGetEntryHalfword(target, stat);
}

/* Whether every stat the skill changes is at its limit; false for a skill that changes none. */
static bool buffsAreWasted(const SkillDataRecord *skill, s32 target)
{
    static const u8 stats[3] = {BTL_STAT_ATTACK, BTL_STAT_DEFENSE, BTL_STAT_ACCURACY};
    bool changesAny = false;

    for (s32 i = 0; i < 3; ++i) {
        s32 steps = skill->use.statChanges[i];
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
    const SkillDataRecord *skill = action->skill;
    s32 target = action->target;

    if (!isPresent(target) || skill == NULL || action->hit == BTL_HIT_DRAINED || action->hit == BTL_HIT_NULLED) {
        return;
    }
    if (skill->sort.category != 4 && skill->use.statChanges[0] == 0 && skill->use.statChanges[1] == 0 &&
        skill->use.statChanges[2] == 0 && !(skill->range.rangeFlags & 2)) {
        return;
    }
    s32 panelId = btlEffectGetPanelId(g_btlAux);
    s32 followUpFrame = btlEffectGetPanelFrame(g_btlAux) + action->frame;
    btlReflectQueueTargetWithFollowup(btlEffectGetPanelFrame(g_btlAux) + action->frame, action->unit, action->skillId,
                                      action->record(target), followUpFrame, panelId);
    extendFrames(action, target, action->frame, 10, 15);

    BtlEntry *entry = btlMainFindEntryByListedId(action->battle(), target);
    if (skill->sort.category != 4 && buffsAreWasted(skill, target)) {
        btlUnitClearMatchingPairs(action->state, target, BTL_TARGET_AFFECTED);
        btlUnitAddTargetResult(action->state, target, BTL_TARGET_WASTED);
        if (entry != NULL && (entry->flags & BTL_ENTRY_FLAG_GUEST)) {
            btlUnitClearMatchingPairs(action->state, target, BTL_TARGET_WASTED);
        }
    }
    const SkillEffectRecord *effect = dataTable11Sub2GetRecord(action->skillId);
    if (effect != NULL && (effect->flags & 2) && entry != NULL && (entry->flags & BTL_ENTRY_FLAG_GUEST)) {
        btlUnitClearMatchingPairs(action->state, target, BTL_TARGET_AFFECTED);
    }
    showUntil(action->unit, btlEffectGetPanelFrame(g_btlAux) + action->frame);
    action->frame += 10;
}

/* Gives the attacker its share of the damage. */
static void healAttacker(ActionOnTarget *action, s32 frame)
{
    BtlUnit *unit = action->unit;
    s32 delay = 10;

    if ((action->hpDrained <= 0 && action->mpDrained <= 0) || !action->countsDamage) {
        return;
    }
    s32 hp = action->hpDrained > 0 ? action->hpDrained : -1;
    s32 mp = action->mpDrained > 0 ? action->mpDrained : -1;
    if (action->skipsEffects()) {
        delay = 0;
    }
    if (action->record(action->attacker)->participant.combatantIndex >= 0 &&
        (recordEntry(action, action->attacker)->data.statusFlags & BTL_STATUS_HEALS_ONE)) {
        hp = hp > 1 ? 1 : hp;
        mp = mp > 1 ? 1 : mp;
    }
    s32 panelId = btlEffectGetPanelId(g_btlAux) + delay;
    s32 numberFrame = btlEffectGetNumberFrame(g_btlAux, 1) + delay;
    s32 panelFrame = btlEffectGetPanelFrame(g_btlAux) + delay;
    btlQueueHeal(action->frame + delay, unit, action->record(action->attacker), 2, hp, mp, -1, 0, panelFrame,
                 numberFrame, panelId, 0, 0);
    if (hp > 0) {
        btlUnitChangeTargetHp(action->state, unit, action->attacker, hp);
    }
    extendFrames(action, action->attacker, frame + 5, 15, 20);
    showUntil(unit, btlEffectGetNumberFrame(g_btlAux, 1) + delay);
}

/* Queues the target's counter, then what its allies add. */
static void queueCounters(const ActionOnTarget *action)
{
    if (!btlUnitTargetIsDefeated(action->state, action->unit, action->attacker)) {
        const BtlEntry *entry = btlMainFindEntryByListedId(action->battle(), action->target);
        if (!(entry->data.statusFlags & BTL_STATUS_CANNOT_ANSWER) &&
            (!(entry->flags & BTL_ENTRY_FLAG_PLAYER) || !questCurrentIsFlagged())) {
            u32 skillId = btlRollPassiveSkill(action->target);
            if (skillId != 0) {
                BtlPendingCommand command;
                command.kind = BTL_COMMAND_COUNTER;
                command.unitIndex = action->record(action->target)->participant.combatantIndex;
                command.first = action->record(action->attacker)->participant.combatantIndex;
                command.second = skillId;
                btlAppendPendingCommand(action->battle(), command);
            }
        }
    }
    btlQueueAllyFollowUps(action->state, action->unit, action->target, action->attacker);
}

/* The fall of the target, the battle's outcome and its script. */
static void defeatTarget(const ActionOnTarget *action)
{
    BtlMainState *battle;
    s32 target = action->target;

    btlShowListedActionMessage(action->state, action->unit, target, btlEffectGetDeathFrame(g_btlAux, 0), 0);
    if (recordEntry(action, target)->flags & BTL_ENTRY_FLAG_ENEMY) {
        battle = action->battle();
        if (battle->winCondition.kind == 1 && action->hit != BTL_HIT_REPELLED) {
            battle->core.result = 13;
        }
        battle = action->battle();
        if (battle->winCondition.kind == 2 && action->ailmentsShown == 0) {
            battle->core.result = 13;
        }
    }
    if (btlEventSelectDefeatTrigger(g_btlEvent, action->record(target), 1)) {
        btlEventSelectDefeatTrigger(g_btlEvent, action->record(target), 0);
    } else if (recordEntry(action, target)->flags & BTL_ENTRY_FLAG_ENEMY) {
        action->unit->enemyFell = 1;
    }
}

/* Notes what the action costs in press turns. Stopping the attack only counts against the other side. */
static void noteTurnResult(const ActionOnTarget *action)
{
    BtlUnit *unit = action->unit;

    switch (action->hit) {
    case BTL_HIT:
        switch (action->critical) {
        case BTL_CRITICAL_NONE:
        case BTL_CRITICAL_RESISTED:
            raiseTurnResult(unit, BTL_TURN_NORMAL);
            break;
        case BTL_CRITICAL_HIT:
            raiseTurnResult(unit, BTL_TURN_CRITICAL);
            break;
        case BTL_CRITICAL_WEAKNESS:
            raiseTurnResult(unit, BTL_TURN_WEAKNESS);
            break;
        case BTL_CRITICAL_NO_EFFECT:
            raiseTurnResult(unit, BTL_TURN_NO_EFFECT);
            break;
        }
        break;
    case BTL_HIT_REPELLED:
        raiseTurnResult(unit, valueRangeSameSide(action->attacker, action->aimedAt) ? BTL_TURN_NORMAL
                                                                                  : BTL_TURN_REPELLED);
        break;
    case BTL_HIT_DRAINED:
        raiseTurnResult(unit, valueRangeSameSide(action->attacker, action->aimedAt) ? BTL_TURN_NORMAL
                                                                                  : BTL_TURN_DRAINED);
        break;
    case BTL_HIT_NULLED:
        raiseTurnResult(unit, valueRangeSameSide(action->attacker, action->aimedAt) ? BTL_TURN_NORMAL
                                                                                  : BTL_TURN_NULLED);
        break;
    }
}

extern "C" {

/* Applies an action to one of its targets. `hit` is btlRollHit's result (up to BTL_HIT_NULLED), `hits` how often the
 * action strikes and `order` the target's place among the action's targets. `*weakFrame` receives the frame of the
 * first hit after an affinity was raised to its minimum. The changes are queued for the display from `frame` on. */
void btlActionApplyToTarget(BtlMainState **state, BtlUnit *unit, s32 hit, u32 skillId, s32 equipmentId, s32 itemId,
                            s32 attackerId, s32 targetId, s32 hits, s32 frame, s32 order, s32 *weakFrame, f32 rate)
{
    ActionOnTarget action;

    action.state = state;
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
    action.dead = false;
    action.ailmentsShown = 0;
    action.countsDamage = true;
    action.hpDealt = action.mpDealt = 0;
    action.hpHealed = action.mpHealed = 0;
    action.hpDrained = action.mpDrained = 0;
    action.defeatKind = unit->effectKind;
    action.physicalHit = false;

    /* The rolls against the target the action was aimed at. */
    action.skill = skillDataFindById(skillId);
    action.rate = btlGetAffinityRate(attackerId, targetId) * rate;
    action.ailments = btlRollAilments(skillId, equipmentId, itemId, action.rate, attackerId, targetId, 0);
    action.cured = btlGetApplicableAilmentMask(skillId, itemId, attackerId, targetId);
    s32 saved = unit->unk584;
    action.critical = btlRollCritical(skillId, equipmentId, itemId, attackerId, targetId, 0);
    if (hit == BTL_HIT_REPELLED) {
        unit->unk584 = saved;
    }
    if (action.critical == BTL_CRITICAL_HIT) {
        action.rate = mathScaleThreeHalves(attackerId, 1, action.rate);
    } else if (action.critical == BTL_CRITICAL_WEAKNESS) {
        action.rate = btlScaleWeakness(action.rate);
    }
    if (unit->mode == 4) {
        const PassiveSkillRecord *passive = passiveSkillLookupRecord(unit->parameter);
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
    if (action.battle()->editorMask & BTL_EDITOR_ALWAYS_SMIRK) {
        rollAttackerSmirk(&action);
    }
    /* A finishing skill that did not find the ailment it needs. */
    if (action.critical != BTL_CRITICAL_FINISHES && action.skill != NULL && action.skill->defeats) {
        btlUnitClearMatchingPairs(state, action.target, BTL_TARGET_AFFECTED);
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
    if (isPresent(action.target)) {
        btlMarkSurvivalSkillsUsed(action.target);
    }
    if (action.dead) {
        defeatTarget(&action);
    }
    noteTurnResult(&action);
}

} /* extern "C" */
