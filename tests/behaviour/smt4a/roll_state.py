"""The battle of damage_state.py set up for the hit, critical and ailment rolls."""

from damage_state import ATTACKER, CALLS as DAMAGE_CALLS, DATA as DAMAGE_DATA, TARGET, call_battle, setup_battle, small, w64

CALLS = {**DAMAGE_CALLS, 'sysMemClear': 2, 'btlGetAffinity': 5, 'btlGetPassiveAffinityOverride': 2,
         'source4CCopyHalves': 1, 'dataTable41FindById': 1, 'kindIdStore': 1, 'btlEntryPiercesElement': 2,
         'ailmentGetAffinitySlot': 1, 'itemTableGetItemRecord': 1, 'lcgRandomRange': 1, 'flagsCountSelectedBits': 1, 'btlGetBalanceRow': 0,
         'btlGetStatStepRate': (1, 1), 'btlUnitGet': 1}
DATA = {**DAMAGE_DATA, 'g_btlScriptUnit': 4}
SKILL = 5
KINDS = [1, 1, 2, 4, 5, 10, 10, 12, 29, 30, 31, 32, 32, 33, 34, 35, 36, 37]
MASKS = {8: 2, 0x18: 8, 0x20: 0x10, 0x28: 0x20, 0x40: 0x1000, 0x60: 0x40000000, 0x68: 0x80000000, 0x78: 0x400000000,
         0x80: 0x2000000000, 0x98: 4, 0xA8: 0x40000, 0xB8: 0x4000000, 0xC0: 0x80, 0xC8: 0x100, 0xE8: 0x4000000,
         0x108: 0x4000000000, 0x110: 0x10000000000}


def setup_rolls(m, rng):
    setup_battle(m, rng)
    for at, value in MASKS.items():
        w64(m, m.data['g_btlSkillResponseMasks'] + at, value)
    w64(m, m.state + 0x45A0, rng.choice([0] * 9 + [0x40000]) | rng.choice([0, 0, 4]) | rng.choice([0, 0x4000000]))
    w64(m, m.state + 0x45A8, rng.choice([0] * 17 + [0x80, 0x100, 0x4000000, 0x10000000000]))
    m.w32(m.state + 0x10C, rng.choice([0] * 9 + [0x20000000]))
    m.w8(m.state + 0x120, rng.choice([0, 1, 3, 5]))
    m.w8(m.state + 0x122, rng.randrange(-60, 60))
    for entry in (m.attacker, m.target):
        w64(m, entry, 1 | rng.choice([2, 8, 8, 0x10, 0x10, 0x20]) | rng.choice([0] * 11 + [0x1000, 0x400000000]))
        m.w32(entry + 0x74 + 4 * 19, rng.choice([0] * 9 + [1]))
        m.w32(entry + 0x74 + 4 * 25, rng.choice([0] * 5 + [1]))
        m.w16(entry + 0x274, rng.choice([0, 0, 0, 0x10, 0x10, 0x40, 0x80, 0x100, 0x200, 0x1000, 0x1000, 0x20, 0x840,
                                         rng.getrandbits(16)]))
        m.w8(entry + 0x31F, rng.randrange(101))
        m.w16(entry + 0x322, rng.choice([1, 1, 2]))
        m.w16(entry + 0x324, rng.choice([0, SKILL, 0x189]))
        m.w32(entry + 0x3F8, small(rng, 0x1000))
        m.w32(entry + 0x3FC, small(rng, 0x1234))
        candidate = m.alloc(0x20)
        m.w16(candidate + 0x16, rng.choice([0, 0x100, 0x100]))
        m.w32(entry + 0x404, rng.choice([0, candidate, candidate]))
        if rng.random() < 0.5:
            m.w16(entry + 0x27A, rng.randrange(1, 20))
        if rng.random() < 0.5:
            for k in range(3, 5):
                m.w16(entry + 0x268 + 2 * k, rng.randrange(80, 130))
    m.skill_id = rng.choice([0, SKILL, SKILL, SKILL])
    m.w8(m.skill + 0x23, rng.choice([0, 0, 1, 1, 2, 2, 2, 2, 4, 8, 8, rng.randrange(13)]))
    m.w16(m.skill + 0x26, rng.randrange(20))
    m.w32(m.skill + 0x28, rng.getrandbits(32))
    m.w8(m.skill + 0x2F, small(rng, *KINDS))
    m.w8(m.skill + 0x31, small(rng, 30))
    m.w16(m.skill + 0x3A, rng.choice([0] * 7 + [0x1000, 0x2000, 0x4000, 0x8000]))
    m.w32(m.skill + 0x3C, rng.choice([0, 0, 0x1000]))
    m.w8(m.skill + 0x45, rng.choice([0] * 20 + KINDS))
    for at in (0x54, 0x56, 0x60):
        m.w8(m.skill + at, rng.choice([0] * 11 + [1]))
    m.w8(m.skill + 0x4C, rng.randrange(16))
    m.w16(m.skill + 0x86, rng.choice([0, 0, 1, 3]))
    if rng.random() < 0.8:
        m.write(m.item + 0x34, bytes(6))
    m.w8(m.item + 0x3A, rng.choice([0, 0, 0x80, 3]))
    m.w16(m.item + 0x32, rng.choice([0, SKILL]))
    m.w32(m.item + 0x68, rng.choice([0, 0x10]))
    summary = bytearray(m.summary)
    summary[0] = rng.randrange(3)
    summary[2] = rng.choice([0, 1, 3, 6, 7])
    summary[4] = rng.choice([0, 0, 1, 1, 2, 3, 4])
    summary[6] = rng.randrange(60, 130)
    summary[0xC] = rng.randrange(100)
    summary[0x11] = small(rng, *KINDS, *KINDS)
    summary[0x12] = rng.choice([255, *[rng.randrange(1, 100) for _ in range(7)]])
    summary[0x14] = small(rng, 40, 80)
    summary[0x2E] = rng.choice([0] * 5 + [20])
    m.summary = bytes(summary)
    m.passives = [rng.choice([0, 0, 0, 9]) for _ in range(10)]
    m.passive = m.alloc(0x48)
    m.w8(m.passive + 0x2E, small(rng, 10, 40))
    m.w8(m.passive + 0x30, small(rng, 20))
    m.demon = m.alloc(0xB4)
    for k in range(18):
        m.w8(m.demon + 0xA0 + k, rng.randrange(-9, 10))
    m.scripted = m.alloc(0x600)
    m.w32(m.scripted, rng.choice([0, 0, 0, 0x200]))
    m.w32(m.scripted + 0x28, m.attacker + 0x164)
    m.flag_choices = rng.choice([[0], [0], [0, 0x80000], [0x800000, 0, 0],
                                 [0x10000, 0x20000, 0x40000, 0x1040000, 0x220000, 0]])


def call_roll(m, name, args):
    if name == 'sysMemClear':
        m.write(args[0], bytes(args[1]))
        return args[0] + args[1]
    if name == 'btlGetAffinity':
        return m.rng.choice(m.flag_choices) | m.rng.choice([0, 0, 0, 0x400000]) | m.rng.choice([0, 50, 100, 100, 150])
    if name == 'btlGetPassiveAffinityOverride':
        return m.rng.choice([0] * 9 + [0x10000])
    if name == 'source4CCopyHalves':
        out = m.uc.reg_read(m.arm.UC_ARM_REG_R1)
        for k in range(9):
            m.w16(out + 2 * k, m.passives[k])
        return 0
    if name == 'dataTable41FindById':
        return m.passive if m.rng.random() < 0.9 else 0
    if name == 'kindIdStore':
        m.w32(m.uc.reg_read(m.arm.UC_ARM_REG_R1), args[0] % 21)
        return 0
    if name == 'btlEntryPiercesElement':
        return m.rng.choice([0, 0, 1])
    if name == 'ailmentGetAffinitySlot':
        return {3: 9, 5: 11, 6: 12, 7: 13, 8: 14, 9: 15, 10: 16, 11: 17, 12: 18, 13: 19}.get(args[0], 0)
    if name == 'lcgRandomBetween':
        return m.rng.randrange(-5, 6)
    if name == 'btlGetStatStepRate':
        return m.rng.choice([0.751, 1.0, 1.0, 1.21])
    if name == 'btlUnitGet':
        return m.scripted
    if name == 'demonGetSkillAffinity':
        return m.rng.randrange(-9, 10)
    if name in ('playerGetSkillRank', 'skillSumRankBonuses', 'skillSumAffinityBonuses'):
        return m.rng.randrange(-5, 10)
    if name == 'nkmBaseGetRecord':
        return m.rng.choice([0, m.demon, m.demon, m.demon])
    if name in ('gameFlagIsSet', 'FUN_003f21ec'):
        return m.rng.randrange(2)
    return call_battle(m, name, args)
