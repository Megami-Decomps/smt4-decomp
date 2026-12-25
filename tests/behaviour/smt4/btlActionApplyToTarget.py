"""An action's whole effect on one target (see tools/behave.py)."""

ATTACKER, TARGET, RESERVE = 3, 7, 0x6E
CALLS = {
    'skillDataFindById': 1, 'btlGetAffinityRate': 2, 'btlRollAilments': (6, 1), 'btlGetApplicableAilmentMask': 4,
    'btlRollCritical': 6, 'btlRollHit': 8, 'btlRollSmirk': 3, 'mathScaleThreeHalves': (2, 1),
    'btlScaleWeakness': (0, 1), 'passiveSkillLookupRecord': 1, 'dataTable11Sub2GetRecord': 1,
    'btlUnitAddTargetResult': 3, 'btlUnitClearMatchingPairs': 3, 'btlUnitGet': 1, 'btlTargetMarkSmirk': 3,
    'btlMainFindEntryByListedId': 2, 'frameRangeExtend': 6, 'btlEffectGetNotEffectFrame': 1,
    'btlEffectGetRepeatDelay': 1, 'btlEffectGetNumberFrame': 2, 'btlEffectGetHitFrame': 1, 'btlEffectGetPanelFrame': 1,
    'btlEffectGetPanelId': 1, 'btlEffectGetAilmentFrame': 1, 'btlEffectGetDeathFrame': 2, 'btlReflectInitKind9': 5,
    'btlQueueHelpMessage': 5, 'btlQueueKeyedScalarReflectAction': 7, 'btlReflectQueueTargetEntryAction': 5,
    'btlEntryBuildSummary': 3, 'btlCalcHpChange': (8, 1), 'btlCalcMpChange': (6, 1), 'battleGetEntryHalfword': 2,
    'btlAdjustPropertyClamped': 4, 'btlScriptUnitIsIncapacitated': 1, 'btlSelectSurvivalSkill': 1,
    'btlEntryGetHpDrainRate': 1, 'btlEntryGetMpDrainRate': 1, 'btlUnitTargetIsDefeated': 3,
    'btlEffectFindNamedEntry': 2, 'btlQueueHit': 25, 'questGetCurrentRecordValue6': 0, 'btlMainFindActiveEntry': 1,
    'btlQueueHeal': 13, 'btlUnitChangeTargetHp': 4, 'btlReflectQueueTargetWithFollowup': 6, 'btlGetStatMaximum': 1,
    'btlGetStatMinimum': 1, 'questCurrentIsFlagged': 0, 'btlRollPassiveSkill': 1, 'btlAppendPendingCommand': 5,
    'btlQueueAllyFollowUps': 4, 'btlMarkSurvivalSkillsUsed': 1, 'btlShowListedActionMessage': 5,
    'btlEventSelectDefeatTrigger': 3, 'valueRangeSameSide': 2,
}
DATA = {'g_btlAux': 4, 'g_btlEvent': 4}
ARGS = 12
FRAMES = ('btlEffectGetNotEffectFrame', 'btlEffectGetRepeatDelay', 'btlEffectGetNumberFrame', 'btlEffectGetHitFrame',
          'btlEffectGetPanelFrame', 'btlEffectGetPanelId', 'btlEffectGetAilmentFrame', 'btlEffectGetDeathFrame')


def setup(m, rng):
    m.state, m.actions, m.entries, m.unit = m.alloc(0x4A60), m.alloc(0x70 * 0x114), m.alloc(8 * 0x288), m.alloc(0xF18)
    m.owner, m.weak, m.skill, m.passive = m.alloc(4), m.alloc(4), m.alloc(0x68), m.alloc(0x3C)
    m.effect, m.death, m.block = m.alloc(0xC), m.alloc(0x16), m.alloc(0x200)
    m.w32(m.owner, m.state)
    m.w32(m.state + 0x1E98, m.actions)
    m.w32(m.state + 0x1FC0, m.entries)
    m.w32(m.state + 0xB8, rng.randrange(3))
    m.w32(m.state + 0x44A0, rng.choice([0, 0, 0x80000]))
    m.w32(m.state + 0x44A8, rng.choice([0, 0, 0, 4, 0x20]))
    m.w32(m.state + 0x44AC, rng.choice([0, 0, 1]))
    m.w32(m.state + 0x48B8, rng.randrange(2))
    m.w32(m.state + 0x4A50, rng.choice([0, 0, 0, 55]))
    m.listed = {}
    for index, listed in ((1, ATTACKER), (4, TARGET), (5, RESERVE), (6, 9)):
        entry, action = m.entries + index * 0x288, m.actions + listed * 0x114
        m.listed[listed] = entry
        flags = 1 | rng.choice([2, 8, 0x10, 0x10, 0x20]) | rng.choice([0, 0, 0, 0x40]) | rng.choice([0, 0x100])
        m.w32(entry, flags | rng.choice([0, 0, 0x40000000, 0x80000000]) | rng.choice([0, 0, 0, 0x400000]))
        m.w32(entry + 4, rng.randrange(2))
        m.w16(entry + 8, listed)
        m.w32(entry + 0xC4, 3)
        m.w32(entry + 0xC8, rng.choice([0, 0, 1]))
        m.w16(entry + 0x1B6, rng.randrange(1, 900))
        m.w16(entry + 0x1C6, rng.choice([0, 0, 8, 0x80]))
        m.w32(action + 0x50, 1 | rng.choice([0, 0x400]))
        m.w32(action + 0x5C, rng.randrange(30))
        m.w16(action + 0x60, rng.choice([index, index, index, index, -1]) if not flags & 0x40 else index)
        m.w16(action + 0x62, listed)
        state = m.unit + 0x9D0 + listed * 10
        m.w16(state, rng.randrange(40))
        m.w16(state + 4, rng.choice([0, 1, 50, 300]))
    for listed in (TARGET, RESERVE):    # retail reads the entry before the record without looking at -1
        m.w16(m.actions + listed * 0x114 + 0x60, 4 if listed == TARGET else 5)
    m.w32(m.unit, rng.choice([0, 0x100, 0x200]))
    m.w32(m.unit + 0x10, rng.randrange(-2, 9))
    m.w32(m.unit + 0x1C, rng.randrange(60))
    m.w32(m.unit + 0x20, m.listed[ATTACKER])
    m.w32(m.unit + 0x28, m.block)
    m.w32(m.unit + 0x30, rng.choice([0, 0, 1, 4]))
    m.w32(m.unit + 0x580, 77)
    for at in (0x584, 0x588, 0x58C, 0x594):
        m.w32(m.unit + at, rng.randrange(100))
    m.w32(m.unit + 0x598, rng.randrange(2))
    used = rng.choice([6, 6, 6, 133])
    for k in range(133):
        listed, result = rng.choice([(TARGET, 3), (TARGET, 1), (5, 3), (0, 0)]) if k < used else (-1, 0)
        m.w32(m.unit + 0x5A8 + 8 * k, listed)
        m.w32(m.unit + 0x5AC + 8 * k, result)
    m.w16(m.block + 0x14C, rng.randrange(1, 9))
    m.w32(m.weak, rng.choice([0, 0, 9]))
    m.w8(m.skill + 0x23, rng.choice([0, 1, 4]))
    m.w32(m.skill + 0x28, rng.choice([2, 6, 7]) << 12)
    for k in range(3):
        m.w8(m.skill + 0x32 + k, rng.choice([0, 0, 1, 0xFF]))
    m.w8(m.skill + 0x35, rng.choice([0, 0, 2]))
    m.w8(m.skill + 0x44, rng.choice([0, 0, 1]))
    m.w8(m.passive + 0x2D, rng.choice([0, 50]))
    m.w32(m.effect + 8, rng.randrange(8))
    m.w16(m.death + 0x12, rng.choice([4, 5]))
    m.skips = rng.random() < 0.25
    m.kind = rng.choice([0, 0, 0, 3, 4, 7, 9])
    m.element = rng.choice([1, 2, 6, 7])
    m.idle = rng.random() < 0.3         # an action without any effect
    target = rng.choice([TARGET, TARGET, TARGET, RESERVE])
    return [m.owner, m.unit, rng.choice([0, 0, 1, 2, 3]), rng.choice([0, 5]), 11, 12, ATTACKER, target,
            rng.choice([1, 1, 2, 3]), rng.randrange(50), rng.randrange(3), m.weak, 1.0]


def call(m, name, args):
    rng = m.rng
    if name in FRAMES:
        return rng.choice([-1, 5, 12, 20, 30])
    if name == 'skillDataFindById':
        return m.skill if args[0] else 0
    if name == 'btlUnitGet':
        return m.unit
    if name in ('btlGetAffinityRate', 'mathScaleThreeHalves', 'btlScaleWeakness'):
        return rng.choice([0.5, 1.0, 1.5])
    if name in ('btlEntryGetHpDrainRate', 'btlEntryGetMpDrainRate'):
        return rng.choice([0.0, 0.0, 0.3])
    if name == 'btlRollAilments':
        return 0 if m.idle else rng.choice([0, 0, 2, 0x40])
    if name == 'btlGetApplicableAilmentMask':
        return 0 if m.idle else rng.choice([0, 0, 0x100])
    if name == 'btlRollCritical':
        m.w32(m.unit + 0x584, 1234)
        return rng.choice([0, 1, 1, 2, 3, 5])
    if name == 'btlRollHit':
        return rng.choice([0, 1, 2, 3, 5])
    if name == 'passiveSkillLookupRecord':
        return rng.choice([0, m.passive])
    if name == 'dataTable11Sub2GetRecord':
        return rng.choice([0, m.effect])
    if name == 'btlMainFindEntryByListedId':
        return m.listed.get(args[1], 0)
    if name == 'btlMainFindActiveEntry':
        return rng.choice([0, m.listed[9]])
    if name == 'btlEntryBuildSummary':
        m.write(args[0], bytes([1, 0, m.element, 0, m.kind, 0]) + bytes(0x1C))
        return 0
    if name in ('btlCalcHpChange', 'btlCalcMpChange'):
        return -1 if m.idle else rng.choice([-1, -1, 0, 1, 50, 300, 1200, 120000])
    if name == 'btlScriptUnitIsIncapacitated':
        return m.skips
    if name == 'btlSelectSurvivalSkill':
        return rng.randrange(3)
    if name == 'btlEffectFindNamedEntry':
        return rng.choice([0, m.death])
    if name == 'questGetCurrentRecordValue6':
        return rng.choice([0, 35])
    if name in ('btlGetStatMaximum', 'btlGetStatMinimum', 'battleGetEntryHalfword'):
        return 0 if rng.random() < 0.7 else 3
    if name == 'btlRollPassiveSkill':
        return rng.choice([0, 321])
    if name in ('btlRollSmirk', 'btlUnitTargetIsDefeated', 'btlEventSelectDefeatTrigger', 'valueRangeSameSide',
                'questCurrentIsFlagged'):
        return rng.randrange(2)
    return 0
