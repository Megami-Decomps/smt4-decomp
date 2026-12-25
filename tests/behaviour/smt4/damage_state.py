"""The battle the damage scenarios of this folder run in: an attacker, a target, a skill and an item."""

import struct

ATTACKER, TARGET, RESERVE = 3, 7, 0x6D
CALLS = {'btlGetMainState': 0, 'btlFindEntryBlockByMemberId': 2, 'btlMainFindEntryByListedId': 2, 'skillDataFindById': 1,
         'btlEntryBuildSummary': 3, 'playerGetSkillRank': 1, 'skillSumRankBonuses': 3}


def small(rng, *values):
    return rng.choice([0, 0, *values])


def setup_battle(m, rng):
    m.state, m.attacker, m.target = m.alloc(0x4A00), m.alloc(0x288), m.alloc(0x288)
    m.skill, m.item, m.unit, m.row, m.weapon = m.alloc(0x68), m.alloc(0x80), m.alloc(0x604), m.alloc(0x24), m.alloc(0xB0)
    m.w32(m.state + 0x44A0, rng.choice([0, 0, 0, 0x40000]))
    m.w32(m.state + 0x44AC, rng.choice([0, 0, 0, 0x40]))
    m.w32(m.state + 0xE0, rng.choice([0, 0, 0, 0x20000000]))
    for entry in (m.attacker, m.target):
        m.w32(entry, 1 | rng.choice([2, 4, 8, 0x10, 0x100]))
        m.w8(entry + 0xCC, rng.choice([0, 4]))
        hp = rng.choice([1, 2, 3, rng.randrange(1, 1000)])
        m.w16(entry + 0x1B4, hp)
        m.w16(entry + 0x1B6, rng.randrange(hp, 1000))
        m.w16(entry + 0x1B8, rng.randrange(1000))
        m.w16(entry + 0x1BA, rng.randrange(1000))
        for k in range(5):
            m.w16(entry + 0x1BC + 2 * k, rng.randrange(1, 300))
        m.w16(entry + 0x1C6, rng.getrandbits(16))
        m.w8(entry + 0x217, rng.randrange(3))
        for k in range(18):
            m.w16(entry + 0x1F2 + 2 * k, rng.randrange(6) << 10 | rng.randrange(1024))
    m.w8(m.skill + 0x23, rng.choice([0, 1, 1, 1, 3, 3, 8, 8, rng.randrange(12)]))
    m.w16(m.skill + 0x2C, rng.randrange(400))
    m.w16(m.skill + 0x36, rng.choice([0, 4000, 0xF000 | 4000, rng.getrandbits(16)]))
    m.w32(m.skill + 0x38, small(rng, 0, 0, 0x8000, 0x10000, 0x800000, 0x20000000))
    m.w8(m.skill + 0x43, small(rng, 30, 100))
    m.w8(m.skill + 0x44, small(rng, 1))
    m.w8(m.skill + 0x47, small(rng, 0, 25))
    m.w8(m.skill + 0x49, small(rng, 0, 1))
    m.w16(m.skill + 0x4C, small(rng, 20, 200))
    m.w8(m.skill + 0x4E, small(rng, 1))
    if rng.random() < 0.4:      # a plain magic skill
        m.w8(m.skill + 0x23, 1)
        for at, size in ((0x38, 4), (0x43, 1), (0x47, 1), (0x49, 1), (0x4c, 2)):
            m.write(m.skill + at, bytes(size))
    m.w16(m.item + 0x64, small(rng, 1, 50))
    m.w16(m.item + 0x66, small(rng, 1, 50))
    m.w8(m.item + 0x68, small(rng, 1, 50, 100))
    m.w8(m.item + 0x69, small(rng, 1, 50, 100))
    m.w16(m.unit + 0xE, rng.randrange(1000))
    m.w16(m.unit + 0x10, rng.randrange(1000))
    m.w8(m.weapon + 0x52, rng.choice([2, 3]))
    for k in range(9):
        m.write(m.row + 4 * k, struct.pack('<f', rng.choice([0.5, 0.7, 1.0, 1.3, 1.4])))
    summary = bytearray(0x22)
    summary[2] = rng.choice([0, 1, 1, 3])
    summary[8] = rng.choice([100, 100, 150])
    summary[0xA] = rng.randrange(200)
    for k in range(3):
        summary[0xE + k] = rng.choice([0, 50, 150])
    summary[0x1D], summary[0x1E] = rng.choice([(1, 0), (1, 0), (1, 1), (0, 1), (0, 0)])
    summary[0x1F], summary[0x20] = rng.choice([(1, 1), (1, 3), (2, 5)])
    m.summary = bytes(summary)


def call_battle(m, name, args):
    entries = {ATTACKER: m.attacker, TARGET: m.target}
    if name == 'btlGetMainState':
        return m.state
    if name == 'btlMainFindEntryByListedId':
        return entries.get(args[1], 0)
    if name == 'btlFindEntryBlockByMemberId':
        return entries[args[1]] + 0xCC if args[1] in entries else 0
    if name == 'skillDataFindById':
        return m.skill if 0 < args[0] < 0x8000 else 0
    if name == 'itemTableGetItemRecord':
        return m.item if 0 < args[0] < 0x8000 else 0
    if name == 'itemTableGetEquipmentRecord':
        return m.weapon
    if name == 'gameGetUnitRecord':
        return m.unit
    if name == 'btlEntryBuildSummary':
        m.write(args[0], m.summary)
        return 0
    if name in ('playerGetSkillRank', 'skillSumRankBonuses'):
        return m.rng.randrange(10)
    if name in ('btlCalcMagicDamage', 'btlCalcPhysicalDamage'):
        return m.rng.choice([0, 1, 40, 150, 299, 700, 1500])
    if name in ('btlGetStatStepRate', 'btlGetPassiveTargetFlagRate', 'battleGetPassiveAffinityMultiplier'):
        return m.rng.choice([0.625, 1.0, 1.4, 2.5])
    if name == 'btlGetBalanceRow':
        return m.row
    if name in ('randRange',):
        return m.rng.randrange(args[0] + 1)
    if name == 'flagWordTestBit':
        return m.rng.randrange(2)
    return 0
