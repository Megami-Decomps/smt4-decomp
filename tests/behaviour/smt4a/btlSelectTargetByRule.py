"""Battles of random combatants, every rule with a fitting argument (see tools/behave.py)."""

ARGS = 4
RETURNS = False
CALLS = {'btlUnitGet': 1, 'btlEntryBuildSummary': 3, 'btlActionClassifyTargetSide': 5, 'itemTableGetItemRecord': 1,
         'btlMarkReachableEntries': 2, 'btlUnitMarkTargetCandidates': 3, 'lcgRandomRange': 1,
         'btlActionRollRandomTargets': 1, 'btlActionMarkRandomTargetableUnit': 1, 'btlAiMarkLowestHpTarget': 1,
         'btlAiMarkHighestHpTarget': 2, 'btlActionMarkRandomStatusTarget': 2, 'btlAiMarkLowestLevelTarget': 1,
         'btlAiFilterCandidatesByExclusionChance': 4}
DATA = {'g_btlAction': 0x1B8, 'DAT_00571168': ('g_btlAction', 0x30), 'g_btlTargetableMask': ('g_btlAction', 0x58),
        'g_btlScriptUnit': ('g_btlAction', 4)}

ENTRIES, ENTRY_SIZE = 109, 0x408


def setup(m, rng):
    m.state = m.alloc(0x5000)
    m.owner = m.alloc(4)
    m.unit = m.alloc(0x1250)
    m.item = m.alloc(0x6C)
    entries = m.alloc(ENTRIES * ENTRY_SIZE)
    action = m.data['g_btlAction']
    m.w32(action + 4, m.owner)
    for offset, flag in ((0x10, 1), (0x30, 0x10), (0x38, 0x20), (0x40, 0x40), (0x58, 0x400)):
        m.w32(action + offset, flag)
        m.w32(action + offset + 4, 0)
    m.w32(m.owner, m.state)
    m.w32(m.state + 0x1FFC, entries)
    share = rng.choice([0.05, 0.3, 1])
    for i in range(ENTRIES):
        entry = entries + i * ENTRY_SIZE
        m.w32(entry, rng.choice([0, 0x10, 0x20]) | (0x400 if rng.random() < share else 0))
        m.w16(entry + 0x6E, i)
        for k in range(50):
            m.w32(entry + 0x74 + 4 * k, rng.choice([-1, 0, 1]))     # stat steps
        m.w16(entry + 0x166, rng.randrange(3))                      # id
        for vital in (0x258, 0x260):                                # hp and mp, then their maximum
            most = rng.randrange(1, 100)
            m.w32(entry + vital, rng.randrange(most + 1))
            m.w32(entry + vital + 4, most)
        m.w16(entry + 0x274, rng.getrandbits(16))                   # status
        for k in range(21):
            m.w16(entry + 0x2B6 + 2 * k, rng.randrange(6) << 10 | rng.randrange(1024))
            m.w8(entry + 0x2E0 + k, rng.randrange(2))
    acting = rng.randrange(ENTRIES)
    entry = entries + acting * ENTRY_SIZE
    m.w32(m.unit + 0x20, entry)
    m.w32(m.unit + 0x28, entry + 0x164)
    m.w16(m.unit + 0x2C, acting)
    m.w32(m.unit + 0x5A0, 99)
    m.w32(m.unit + 0x5A4, 99)
    m.w16(entry + 0x322, rng.choice([0, 1, 2, 3, 4, 8, 9, 11, 12, 13]))     # action kind
    m.w16(entry + 0x324, rng.randrange(0x200))
    m.w16(m.item + 0x32, rng.choice([0, 7]))
    m.w8(m.item + 0x3A, rng.choice([0, 0x80]))
    return m.owner, rng.randrange(0x28), rng.randrange(18), rng.randrange(2)


def call(m, name, args):
    if name == 'btlUnitGet':
        return m.unit
    if name == 'itemTableGetItemRecord':
        return m.item
    if name == 'btlAiFilterCandidatesByExclusionChance':
        return max(args[2] - m.rng.choice([0, 0, 1]), 0)
    if name == 'lcgRandomRange':
        # With nobody to draw from the game reads an unset candidate.
        return m.rng.randrange(args[0] + 1) if args[0] != 0xFFFF else m.STOP
    if name == 'btlEntryBuildSummary':
        m.w16(args[0], m.rng.choice([0, 0, 1, 3]))
    if name == 'btlActionClassifyTargetSide' and m.rng.random() < 0.9:
        m.w32(args[3], m.rng.randrange(2))
        m.w32(args[4], m.rng.choice([0, 0, 0, 1, 2]))
    return 0
