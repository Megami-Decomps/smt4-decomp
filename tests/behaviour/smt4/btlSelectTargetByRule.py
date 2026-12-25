"""Battles of random combatants, every rule with a fitting argument (see tools/behave.py)."""

ARGS = 3
RETURNS = False
CALLS = {'btlUnitGet': 1, 'btlEntryBuildSummary': 3, 'btlActionClassifyTargetSide': 5, 'itemTableGetItemRecord': 1, 'FUN_003c83e0': 0,
         'btlUnitMarkTargetCandidates': 3, 'randRange': 1, 'btlMarkUnitByHpRank': 2, 'btlGetMainState': 0,
         'btlSelectRandomMarkedUnit': 1, 'btlMarkLowestHpUnit': 1, 'btlMarkHighestHpUnit': 1}

ENTRIES, ENTRY_SIZE = 109, 0x288


def setup(m, rng):
    m.state = m.alloc(0x4A00)
    m.owner = m.alloc(4)
    m.unit = m.alloc(0xF18)
    m.item = m.alloc(0x80)
    entries = m.alloc(ENTRIES * ENTRY_SIZE)
    m.w32(m.owner, m.state)
    m.w32(m.state + 0x1FC0, entries)
    m.w16(m.state + 0x1FC4, rng.choice([1, 2, 3]))
    present = rng.choice([0.02, 0.1, 1])
    for i in range(ENTRIES):
        entry = entries + i * ENTRY_SIZE
        flags = rng.choice([0, 0x10, 0x20])
        if rng.random() < present:
            flags |= 1
        if rng.random() < 0.1:
            flags |= 0x40
        m.w32(entry, flags)
        m.w16(entry + 0x6E, i if rng.random() < 0.95 else -1)
        for k in range(12):
            m.w16(entry + 0x72 + 2 * k, rng.choice([-1, 0, 1]))     # stat steps
        m.w16(entry + 0xCE, rng.randrange(3))                       # id
        m.w16(entry + 0x1B4, rng.randrange(1000))                   # hp
        m.w16(entry + 0x1B8, rng.randrange(1000) if rng.random() < 0.8 else 0)  # mp
        m.w16(entry + 0x1C6, rng.getrandbits(16))                   # status
        for k in range(18):
            m.w16(entry + 0x1F2 + 2 * k, rng.randrange(6) << 10 | rng.randrange(1024))
    acting = rng.randrange(ENTRIES)
    entry = entries + acting * ENTRY_SIZE
    m.w32(m.unit + 0x20, entry)
    m.w32(m.unit + 0x28, entry + 0xCC)
    m.w16(m.unit + 0x2C, acting)
    m.w16(entry + 0x218, rng.choice([0, 1, 2, 3, 4, 8, 9, 11, 12, 13]))     # action kind
    m.w16(entry + 0x21A, rng.randrange(0x200))
    m.w16(m.item + 0x62, rng.choice([0, 7]))
    m.w8(m.item + 0x6A, rng.choice([0, 0x80]))
    return m.owner, rng.randrange(0x1E), rng.randrange(12)


def call(m, name, args):
    if name == 'btlUnitGet':
        return m.unit
    if name == 'btlGetMainState':
        return m.state
    if name == 'itemTableGetItemRecord':
        return m.item
    if name == 'FUN_003c83e0':
        return m.rng.randrange(2)
    if name == 'randRange':
        # With nobody to draw from the game reads an unset candidate.
        return m.rng.randrange(args[0] + 1) if args[0] != 0xFFFF else m.STOP
    if name == 'btlEntryBuildSummary':
        m.w16(args[0], m.rng.choice([0, 0, 1, 3]))
    if name == 'btlActionClassifyTargetSide' and m.rng.random() < 0.9:
        m.w32(args[3], m.rng.randrange(2))
        m.w32(args[4], m.rng.choice([0, 0, 0, 1, 2]))
    return 0
