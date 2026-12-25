"""An action's whole effect on one target (see tools/behave.py)."""

ATTACKER, TARGET, RESERVE = 3, 7, 0x6E
CALLS = {
    'skillDataFindById': 1, 'btlScriptUnitHasFlags': 1, 'btlMotionFindSelection': 2, 'btlMotionFindSequence': 3,
    'btlGetAffinityRate': 2, 'btlRollAilments': 4, 'btlGetCurableAilmentMaskForTarget': 4, 'btlRollCritical': 7,
    'btlRollHit': 7, 'btlRollSmirk': 3, 'mathScaleByCategoryEnabled': (2, 1), 'mathScaleByCategory': (1, 1),
    'dataTable41FindById': 1, 'dataTable11FindById': 1, 'btlUnitAddTargetResult': 3, 'btlUnitClearMatchingPairs': 3,
    'btlUnitGet': 1, 'btlTargetMarkSmirk': 3, 'btlMainFindEntryByListedId': 2, 'btlFindEntryBlockByMemberId': 2,
    'btlCommandExtendAnimationWindow': 6, 'btlEffectGetNotEffectFrame': 1, 'btlEffectGetRepeatDelay': 1,
    'btlEffectGetNumberFrame': 2, 'btlEffectGetHitFrame': 1, 'btlEffectGetPanelFrame': 1, 'btlEffectGetPanelId': 1,
    'btlEffectGetAilmentFrame': 1, 'btlEffectGetDeathFrame': 2, 'btlEffectFindPreferredName': 2,
    'btlReflectInitKind10': 5, 'btlReflectInitKind22': 5, 'btlReflectInitKind23': 5, 'btlReflectCreateKind41': 3,
    'btlQueueHelpMessage': 5, 'btlQueueNamedHelpMessage': 6, 'btlQueueActionMessage': 7,
    'btlReflectQueueTargetEntryAction': 6, 'btlReflectQueueTargetWithFollowup': 6,
    'btlReflectQueueParameterTargetWithFollowup': 7, 'btlEntryBuildSummary': 3, 'btlCalcHpChange': (8, 1),
    'btlCalcMpChange': (6, 1), 'btlFindEntryValue': 2, 'btlAdjustPropertyClamped': 4, 'btlSlotSetStoreValue': 3,
    'btlGetStatMinimum': 1, 'btlGetStatMaximum': 1, 'btlSelectSurvivalSkill': 1, 'btlEntryGetHpDrainRate': 1,
    'btlEntryGetMpDrainRate': 1, 'btlUnitTargetIsDefeated': 3, 'btlUnitChangeTargetHp': 4, 'btlQueueHit': 26,
    'btlQueueHeal': 15, 'gameFlagIsSet': 1, 'gameFlagSetValue': 3, 'FUN_003f21ec': 1, 'FUN_004c6b8c': 2,
    'btlDowngradeRandomResistance': 1, 'btlCombatantGetSummaryValues': 1, 'btlGetAffinity': 5, 'randRange': 1,
    'halfTable152TopIs2': 2, 'btlRollPassiveSkill': 1, 'btlRollFollowUpSkill': 1, 'btlGetAttackAnswerSkill': 1,
    'btlHasWeaknessAnswer': 1, 'btlAppendPendingCommand': 5, 'battleRecordUnitMaskHistoryEvents': 1,
    'battleApplyInteractionSelection': 5, 'btlEventSelectDefeatTrigger': 3, 'btlHasDuplicateEnemyDemonId': 2,
    'FUN_003f0254': 2, 'btlStateHasSelectionGateFlag': 1, 'valueRangeSameSide': 2,
}
MASKS = {    # offsets in g_btlAction
    0x10: 1, 0x18: 2, 0x20: 4, 0x28: 8, 0x30: 0x10, 0x38: 0x20, 0x40: 0x40, 0x48: 0x80, 0x50: 0x100, 0x58: 0x400,
    0x60: 0x1000, 0x68: 0x20000, 0x70: 0x40000, 0x78: 0x400000, 0x80: 0x1000000, 0x88: 0x20000000, 0x90: 0x40000000,
    0x98: 0x80000000, 0xA0: 1 << 32, 0xA8: 2 << 32, 0xB0: 4 << 32, 0xB8: 8 << 32, 0xC0: 0x10 << 32, 0xC8: 0x20 << 32,
    0xD0: 0x40 << 32, 0xD8: 4, 0xE0: 0x40, 0xE8: 0x80, 0xF0: 0x100, 0xF8: 0x200, 0x100: 0x800, 0x108: 0x1000,
    0x110: 0x2000, 0x118: 0x8000, 0x120: 0x20000, 0x128: 0x40000, 0x130: 0x80000, 0x138: 0x400000, 0x140: 0x1000000,
    0x148: 2 << 32, 0x150: 0x20 << 32, 0x158: 0x80 << 32, 0x160: 0x100 << 32, 0x168: 0x200 << 32, 0x170: 0x400 << 32,
    0x178: 0x800 << 32, 0x180: 0x1000 << 32, 0x188: 0x2000 << 32, 0x190: 4, 0x198: 0x20, 0x1A0: 0x400,
    0x1A8: 0x1000000, 0x1B0: 1 << 32,
}
DATA = {'g_btlAux': 4, 'g_btlEvent': 0x30, 'g_btlAction': 0x1B8, 'DAT_00571280': ('g_btlAction', 0x148),
        'DAT_005712a8': ('g_btlAction', 0x170), 'DAT_005712c0': ('g_btlAction', 0x188),
        'DAT_005712e8': ('g_btlAction', 0x1B0)}
ARGS = 12
FRAMES = ('btlEffectGetNotEffectFrame', 'btlEffectGetRepeatDelay', 'btlEffectGetNumberFrame', 'btlEffectGetHitFrame',
          'btlEffectGetPanelFrame', 'btlEffectGetPanelId', 'btlEffectGetAilmentFrame', 'btlEffectGetDeathFrame')


def setup(m, rng):
    m.state, m.roster, m.entries, m.unit = m.alloc(0x4E60), m.alloc(0x70 * 0x1D0), m.alloc(8 * 0x408), m.alloc(0x1250)
    m.owner, m.weak, m.skill, m.passive = m.alloc(4), m.alloc(4), m.alloc(0x88), m.alloc(0x48)
    m.effect, m.death, m.block, m.texts = m.alloc(0x10), m.alloc(0x16), m.alloc(0x2A4), m.alloc(0x200)
    m.selection, m.sequence = m.alloc(0x38), m.alloc(0x68)
    action = m.data['g_btlAction']
    m.w32(action + 8, rng.choice([-1, 0, 4]))
    for at, mask in MASKS.items():
        m.write(action + at, mask.to_bytes(8, 'little'))
    m.w32(m.owner, m.state)
    m.w32(m.state + 0x1ED4, m.roster)
    m.w32(m.state + 0x1FFC, m.entries)
    m.w32(m.state + 0xE4, rng.randrange(3))
    flags = 0
    for bit in (4, 0x1000, 0x1000 << 32, 0x2000 << 32, 0x400 << 32, 2 << 32):
        flags |= rng.choice([0, 0, bit])
    flags |= rng.choice([0, 0, 0, 0x80000])
    m.write(m.state + 0x45A0, flags.to_bytes(8, 'little'))
    m.write(m.state + 0x45A8, (rng.choice([0, 0, 0, 4, 0x20]) | rng.choice([0, 0, 1 << 32])).to_bytes(8, 'little'))
    m.w32(m.state + 0x4BC0, rng.randrange(2))
    m.w32(m.state + 0x4D5C, rng.choice([0, 0, 0, 55]))
    m.w32(m.state + 0x4D6C, rng.randrange(-1, 2))
    m.listed = {}
    m.innate = rng.random() < 0.5
    for index, listed in ((1, ATTACKER), (4, TARGET), (5, RESERVE), (6, 9), (2, 10)):
        entry, record = m.entries + index * 0x408, m.roster + listed * 0x1D0
        m.listed[listed] = entry
        flags = 1 | rng.choice([2, 8, 0x10, 0x10, 0x20]) | rng.choice([0, 0, 0, 0x40]) | rng.choice([0, 0x100])
        flags |= rng.choice([0, 0, 0x40000000, 0x80000000]) | rng.choice([0, 0, 0, 0x400000])
        flags |= rng.choice([0, 1]) << 32 | rng.choice([0, 0, 0, 8]) << 32 | rng.choice([0, 0x20, 0x20, 0x60]) << 32
        m.write(entry, flags.to_bytes(8, 'little'))
        m.w16(entry + 8, listed)
        m.w32(entry + 0x154, 3)
        m.w32(entry + 0x158, rng.choice([0, 0, 1]))
        m.w16(entry + 0x166, 40 + index)
        m.w8(entry + 0x239, rng.randrange(2))
        m.w8(entry + 0x23A, rng.randrange(2))
        m.w32(entry + 0x25C, rng.randrange(1, 900))
        m.w16(entry + 0x274, rng.choice([0, 0, 8, 0x80, 0x10]))
        for slot in range(21):
            m.w16(entry + 0x28C + 2 * slot, rng.choice([100, 100, 0x87D]))
            m.w16(entry + 0x2B6 + 2 * slot, rng.randrange(0x1000))
        m.w32(record + 0x50, rng.choice([1, 0x81, 0x81, 0x80]) | rng.choice([0, 0x400]))
        m.w32(record + 0x64, rng.randrange(30))
        m.w16(record + 0x68, rng.choice([index, index, index, index, -1]))
        m.w16(record + 0x6A, listed)
        state = m.unit + 0x9E0 + listed * 0x10
        m.w16(state, rng.randrange(40))
        m.w32(state + 4, rng.choice([0, 1, 50, 300]))
    for listed in (TARGET, RESERVE):    # retail reads the entry before the record without looking at -1
        m.w16(m.roster + listed * 0x1D0 + 0x68, 4 if listed == TARGET else 5)
    if rng.random() < 0.5:              # and with -1 allowed where nothing else reads the entry
        m.w16(m.roster + ATTACKER * 0x1D0 + 0x68, 1)
    m.w32(m.unit, rng.choice([0, 0x100, 0x200]) | rng.choice([0, 0, 0x20000]) | rng.choice([0, 0, 0x80000]))
    m.w32(m.unit + 0x10, rng.randrange(-2, 9))
    m.w32(m.unit + 0x1C, rng.randrange(60))
    m.w32(m.unit + 0x20, m.listed[ATTACKER])
    m.w32(m.unit + 0x28, m.block)
    m.w32(m.unit + 0x30, rng.choice([0, 0, 0, 1, 4, 5]))
    m.w32(m.unit + 0x580, 77)
    for at in (0x584, 0x588, 0x58C, 0x594):
        m.w32(m.unit + at, rng.randrange(100))
    m.w32(m.unit + 0x598, rng.randrange(2))
    m.w16(m.unit + 0x1244, rng.randrange(-1, 9))
    used = rng.choice([6, 6, 6, 133])
    for k in range(133):
        listed, result = rng.choice([(TARGET, 3), (TARGET, 1), (5, 3), (0, 0)]) if k < used else (-1, 0)
        m.w32(m.unit + 0x5B8 + 8 * k, listed)
        m.w32(m.unit + 0x5BC + 8 * k, result)
    m.w16(m.block + 0x1BE, rng.randrange(1, 9))
    m.w8(m.selection + 2, rng.randrange(1, 5))
    m.w32(m.sequence + 0x64, rng.randrange(12))
    m.w32(m.weak, rng.choice([0, 0, 9]))
    m.w16(m.skill + 0x20, 1234)
    m.w8(m.skill + 0x23, rng.choice([0, 1, 4]))
    m.w32(m.skill + 0x28, rng.choice([2, 6, 7]) << 11)
    for k in range(4):
        m.w8(m.skill + 0x32 + k, rng.choice([0, 0, 1, 0xFF, 0xFB]))
    m.w8(m.skill + 0x38, rng.choice([0, 0, 2]))
    m.w8(m.skill + 0x39, rng.choice([0, 0x20]))
    m.w8(m.skill + 0x4C, rng.choice([0, 0, 1]))
    m.w8(m.passive + 0x2D, rng.choice([0, 50]))
    m.w32(m.effect + 0xC, rng.randrange(8))
    m.w16(m.death + 0x12, rng.choice([4, 5]))
    m.skips = rng.random() < 0.25
    m.kind = rng.choice([0, 0, 0, 1, 3, 4, 7, 9])
    m.element = rng.choice([1, 2, 6, 7])
    m.unanswered, m.down, m.smirks = rng.choice([0, 0, 1]), rng.randrange(-1, 3), rng.choice([0, 0, 1])
    m.idle = rng.random() < 0.3         # an action without any effect
    m.slot = rng.randrange(-1, 9)
    target = rng.choice([TARGET, TARGET, TARGET, RESERVE])
    return [m.owner, m.unit, rng.choice([0, 0, 0, 1, 2, 3]), rng.choice([0, 5]), 11, 12, ATTACKER, target,
            rng.choice([1, 1, 2, 3]), rng.randrange(50), rng.randrange(3), m.weak, 1.0]


def call(m, name, args):
    rng = m.rng
    if name in FRAMES:
        return rng.choice([-1, 5, 12, 20, 30])
    if name == 'btlScriptUnitHasFlags':
        return m.skips
    if name == 'skillDataFindById':
        return m.skill if args[0] else 0
    if name == 'btlUnitGet':
        return m.unit
    if name == 'btlMotionFindSelection':
        return rng.choice([0, m.selection, m.selection])
    if name == 'btlMotionFindSequence':
        return rng.choice([0, m.sequence, m.sequence])
    if name in ('btlGetAffinityRate', 'mathScaleByCategoryEnabled', 'mathScaleByCategory'):
        return rng.choice([0.5, 1.0, 1.5])
    if name in ('btlEntryGetHpDrainRate', 'btlEntryGetMpDrainRate'):
        return rng.choice([0.0, 0.0, 0.3])
    if name == 'btlRollAilments':
        return 0 if m.idle else rng.choice([0, 0, 2, 0x40, 0x400])
    if name == 'btlGetCurableAilmentMaskForTarget':
        return 0 if m.idle else rng.choice([0, 0, 0x100])
    if name == 'btlRollCritical':
        return rng.choice([0, 1, 1, 2, 3, 5])
    if name == 'btlRollHit':
        return rng.choice([0, 1, 2, 3, 5])
    if name == 'dataTable41FindById':
        return rng.choice([0, m.passive])
    if name == 'dataTable11FindById':
        return rng.choice([0, m.effect])
    if name == 'btlMainFindEntryByListedId':
        return m.listed.get(args[1], m.listed[9])
    if name == 'btlFindEntryBlockByMemberId':
        return rng.choice([0, m.listed[args[1]] + 0x164])
    if name == 'btlEntryBuildSummary':
        summary = bytearray(0x34)
        summary[0], summary[2], summary[4], summary[0x18] = 1, m.element, m.kind, 0x99
        summary[0x24:0x28] = m.down.to_bytes(4, 'little', signed=True)
        summary[0x29], summary[0x33] = m.smirks, m.unanswered
        m.write(args[0], summary)
        return 0
    if name in ('btlCalcHpChange', 'btlCalcMpChange'):
        return -1 if m.idle else rng.choice([-1, -1, 0, 1, 50, 300, 1200, 120000])
    if name == 'btlSelectSurvivalSkill':
        return rng.randrange(3)
    if name == 'btlEffectFindPreferredName':
        return rng.choice([0, m.death])
    if name in ('btlGetStatMaximum', 'btlGetStatMinimum', 'btlFindEntryValue'):
        return 0 if rng.random() < 0.6 else 3
    if name in ('btlRollPassiveSkill', 'btlRollFollowUpSkill', 'btlGetAttackAnswerSkill'):
        return rng.choice([0, 321])
    if name == 'btlDowngradeRandomResistance':
        return m.slot
    if name == 'btlCombatantGetSummaryValues':
        m.w32(m._args(3)[1], m.element)
        m.w32(m._args(3)[2], m.kind)
        return 0
    if name == 'btlGetAffinity':
        return rng.choice([0, 0x800000, 0x10064])
    if name == 'randRange':
        return rng.randrange(args[0] + 2)       # one too many, for the switch's way past its cases
    if name == 'halfTable152TopIs2':
        return (int.from_bytes(m.read(args[0] + 0x152 + 2 * args[1], 2), 'little') >> 10) == 2 and rng.random() < 0.9
    if name == 'btlQueueNamedHelpMessage':
        m.write(m.texts + 0x40 * (args[2] - 65), m.read(args[4], 0x40))     # so that the text is compared too
        return 0
    if name in ('btlRollSmirk', 'btlUnitTargetIsDefeated', 'btlEventSelectDefeatTrigger', 'valueRangeSameSide',
                'gameFlagIsSet', 'FUN_003f21ec', 'FUN_004c6b8c', 'btlHasWeaknessAnswer', 'FUN_003f0254',
                'btlHasDuplicateEnemyDemonId', 'btlStateHasSelectionGateFlag'):
        return rng.randrange(2)
    return 0
