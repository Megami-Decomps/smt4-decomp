"""The battle the damage scenarios of this folder run in: an attacker, a target, a skill and an item."""

import struct

ATTACKER, TARGET, RESERVE = 3, 7, 0x6D
CALLS = {'btlGetMainState': 0, 'btlFindEntryBlockByMemberId': 2, 'btlMainFindEntryByListedId': 2, 'skillDataFindById': 1,
         'btlEntryBuildSummary': 3}
DATA = {'g_btlSkillResponseMasks': 0x118}
PLAYER, PARTY_DEMON, ENEMY, ALWAYS, MARKER = 2, 8, 0x10, 0x40000, 0x4000000000


def small(rng, *values):
    return rng.choice([0, 0, *values])


def w64(m, at, value):
    m.w32(at, value)
    m.w32(at + 4, value >> 32)


def setup_battle(m, rng):
    masks = m.data['g_btlSkillResponseMasks']
    for at, value in ((8, PLAYER), (0x18, PARTY_DEMON), (0x20, ENEMY), (0xA8, ALWAYS), (0x108, MARKER)):
        w64(m, masks + at, value)
    m.state, m.attacker, m.target = m.alloc(0x4CF0), m.alloc(0x408), m.alloc(0x408)
    m.skill, m.item, m.unit, m.row, m.weapon = m.alloc(0x88), m.alloc(0x6C), m.alloc(0x12C), m.alloc(0x28), m.alloc(0x80)
    w64(m, m.state + 0x45A0, rng.choice([0, 0, 0, ALWAYS]))
    w64(m, m.state + 0x45A8, rng.choice([0, 0, 0, MARKER]))
    m.w32(m.state + 0x10C, rng.choice([0, 0, 0, 0x20000000]))
    for entry in (m.attacker, m.target):
        w64(m, entry, 1 | rng.choice([PLAYER, PARTY_DEMON, ENEMY, 0x20]))
        m.w32(entry + 0x160, rng.choice([0, 0, 25, -20]))
        m.w8(entry + 0x164, rng.choice([0, 4]))
        m.w8(entry + 0x239, rng.choice([0, 1]))
        hp = rng.choice([1, 2, 3, rng.randrange(1, 5000)])
        for at, value in ((0x258, hp), (0x25C, rng.randrange(hp, 5001)), (0x260, rng.randrange(1000)),
                          (0x264, rng.randrange(1000))):
            m.w32(entry + at, value)
        for k in range(5):
            m.w16(entry + 0x268 + 2 * k, rng.randrange(1, 300))
        m.w16(entry + 0x274, rng.getrandbits(16))
        m.w16(entry + 0x27A, rng.randrange(1, 100))
        for k in range(21):
            m.w16(entry + 0x2B6 + 2 * k, rng.randrange(6) << 10 | rng.randrange(1024))
        m.w8(entry + 0x320, rng.randrange(3))
        m.w32(entry + 0x3FC, 0x1234)
    m.w8(m.skill + 0x23, rng.choice([0, 1, 1, 1, 3, 3, 8, 8, rng.randrange(12)]))
    m.w16(m.skill + 0x2C, rng.randrange(400))
    m.w16(m.skill + 0x3A, rng.choice([0, 0x8000, 4000, 0xF000 | 4000, rng.getrandbits(16)]))
    m.w32(m.skill + 0x3C, small(rng, 0, 0, 0x800, 0x1000, 0x80000, 0x20000000))
    m.w8(m.skill + 0x4B, small(rng, 30, 100))
    m.w8(m.skill + 0x4C, small(rng, 1))
    m.w8(m.skill + 0x4F, small(rng, 0, 25))
    m.w8(m.skill + 0x55, small(rng, 0, 1))
    m.w16(m.skill + 0x58, small(rng, 20, 200))
    if rng.random() < 0.4:      # a plain magic skill
        m.w8(m.skill + 0x23, 1)
        for at, size in ((0x3c, 4), (0x4f, 1), (0x55, 1), (0x58, 2)):
            m.write(m.skill + at, bytes(size))
    m.w16(m.item + 0x34, small(rng, 1, 50))
    m.w16(m.item + 0x36, small(rng, 1, 50))
    m.w8(m.item + 0x38, small(rng, 1, 50, 100))
    m.w8(m.item + 0x39, small(rng, 1, 50, 100))
    m.w32(m.item + 0x68, small(rng, 4))
    m.w16(m.unit + 0x10, rng.randrange(1000))
    m.w8(m.weapon + 0x22, rng.choice([2, 3]))
    for k in range(10):
        m.write(m.row + 4 * k, struct.pack('<f', rng.choice([0.5, 0.7, 1.0, 1.3, 1.4])))
    summary = bytearray(0x34)
    summary[2] = rng.choice([0, 1, 1, 3])
    summary[8] = rng.choice([100, 100, 150])
    summary[0xA] = rng.randrange(200)
    for k in range(3):
        summary[0xE + k] = rng.choice([0, 50, 150])
    summary[0x16] = rng.randrange(100)
    summary[0x1D], summary[0x1E] = rng.choice([(1, 0), (1, 0), (1, 1), (0, 1), (0, 0)])
    summary[0x1F], summary[0x20] = rng.choice([(1, 1), (1, 3), (2, 5)])
    summary[0x24] = rng.randrange(4)
    summary[0x2C] = rng.randrange(2)
    summary[0x2E] = small(rng, 20)
    summary[0x32] = rng.randrange(2)
    m.summary = bytes(summary)


def call_battle(m, name, args):
    entries = {ATTACKER: m.attacker, TARGET: m.target}
    if name == 'btlGetMainState':
        return m.state
    if name == 'btlMainFindEntryByListedId':
        return entries.get(args[1], 0)
    if name == 'btlFindEntryBlockByMemberId':
        return entries[args[1]] + 0x164 if args[1] in entries else 0
    if name == 'skillDataFindById':
        return m.skill if 0 < args[0] < 0x8000 else 0
    if name == 'itemTableGetItemRecord':
        return m.item if 0 < args[0] < 0x8000 else 0
    if name == 'itemTableGetEquipmentRecord':
        return m.weapon
    if name == 'gameGetSlotRecord':
        return m.unit
    if name == 'recordGetScaledMaximum':
        return m.rng.randrange(1, 1000)
    if name == 'btlEntryBuildSummary':
        m.write(args[0], m.summary)
        return 0
    if name in ('btlCalcMagicDamage', 'btlCalcPhysicalDamage', 'btlCalcHealAmount'):
        return m.rng.choice([0, 1, 25, 45, 150, 299, 700, 1500])
    if name in ('btlGetStatStepRate', 'btlGetPassiveTargetFlagRate', 'battleGetPassiveAffinityMultiplier',
                'btlCalcAilmentRateScale', 'btlGetAffinityPowerScale'):
        return m.rng.choice([0.625, 1.0, 1.4, 2.5])
    if name in ('btlGetSkillPowerBonus', 'btlGetSkillHealBonus'):
        return m.rng.choice([0, 5, 40])
    if name == 'btlGetBalanceRow':
        return m.row
    if name == 'lcgRandomRange':
        return m.rng.randrange(args[0] + 1)
    if name == 'flagsCountSelectedBits':
        return bin(args[0]).count('1')
    if name == 'demonGetSkillAffinity':
        return m.rng.choice([-1, 2])
    if name == 'bitsAt60Test':
        return m.rng.randrange(2)
    return 0
