"""The battle of damage_state.py set up for the hit, critical, smirk and ailment rolls."""

from damage_state import ATTACKER, CALLS as DAMAGE_CALLS, TARGET, call_battle, setup_battle, small

CALLS = {**DAMAGE_CALLS, 'memClear': 2, 'btlSkillHitFlags': 4, 'btlGetPassiveAffinityOverride': 2,
         'btlEntryGetPassiveSkillIds': 1, 'passiveSkillLookupRecord': 1, 'selectionCopySupportedValue': 1,
         'btlEntryPiercesElement': 2, 'ailmentGetAffinitySlot': 1, 'itemTableGetItemRecord': 1, 'randRange': 1,
         'btlGetBalanceRow': 0, 'btlGetStatStepRate': (1, 1)}
SKILL = 5
KINDS = [1, 1, 2, 4, 5, 10, 19, 20, 22, 22]


def setup_rolls(m, rng):
    setup_battle(m, rng)
    m.w32(m.state + 0x44A0, rng.choice([0] * 9 + [0x40000]))
    m.w32(m.state + 0xE0, rng.choice([0] * 9 + [0x20000000]))
    m.w32(m.state + 0x44A8, rng.choice([0] * 17 + [0x80, 0x100, 0x4000000]))
    m.w32(m.state + 0x44AC, rng.choice([0] * 9 + [1]))
    m.w8(m.state + 0xF4, rng.choice([0, 1, 3, 5]))
    m.w8(m.state + 0xF6, rng.randrange(-60, 60))
    for entry in (m.attacker, m.target):
        m.w32(entry, 1 | rng.choice([2, 4, 8, 0x10, 0x10, 0x20]) | rng.choice([0] * 11 + [0x1000]))
        m.w16(entry + 0x1C6, rng.choice([0, 0, 0, 0x10, 0x10, 0x80, 0x100, 0x200, 0x20, rng.getrandbits(16)]))
        m.w8(entry + 0xCC + 0x14A, rng.randrange(101))
        m.w16(entry + 0x218, rng.choice([1, 1, 2]))
    m.skill_id = rng.choice([0, SKILL, SKILL, SKILL])
    m.w8(m.skill + 0x23, rng.choice([0, 0, 1, 1, 2, 2, 2, 2, 8, 8, rng.randrange(13)]))
    m.w32(m.skill + 0x28, rng.getrandbits(32))
    m.w8(m.skill + 0x2F, small(rng, *KINDS))
    m.w8(m.skill + 0x35, rng.choice([0] * 5 + [0x20]))
    m.w16(m.skill + 0x36, rng.choice([0] * 7 + [0x1000, 0x2000, 0x4000, 0x8000]))
    m.w32(m.skill + 0x38, rng.choice([0, 0, 0x10000]))
    for at in (0x48, 0x4A, 0x56):
        m.w8(m.skill + at, rng.choice([0] * 11 + [1]))
    m.w8(m.skill + 0x44, rng.randrange(16))
    if rng.random() < 0.8:
        m.write(m.item + 0x64, bytes(6))
    m.w8(m.item + 0x6A, rng.choice([0, 0, 0x80, 3]))
    m.w16(m.item + 0x62, rng.choice([0, SKILL]))
    summary = bytearray(m.summary)
    summary[2] = rng.choice([0, 1, 3, 6, 7])
    summary[4] = rng.choice([0, 0, 1, 1, 2, 3, 4])
    summary[6] = rng.randrange(60, 130)
    summary[0xC] = rng.randrange(100)
    summary[0x11] = small(rng, *KINDS, *KINDS)
    summary[0x12] = rng.choice([255, *[rng.randrange(1, 100) for _ in range(7)]])
    m.summary = bytes(summary)
    m.passives = [rng.choice([0, 0, 0, 9]) for _ in range(10)]
    m.passive = m.alloc(0x3C)
    m.w8(m.passive + 0x2E, small(rng, 10, 40))
    m.w8(m.passive + 0x30, small(rng, 20))
    m.w8(m.passive + 0x33, small(rng, 1))
    m.flag_choices = rng.choice([[0], [0], [0, 0x80000], [0x80000000, 0, 0], [0x10000, 0x20000, 0x40000, 0x220000, 0]])


def call_roll(m, name, args):
    if name == 'memClear':
        m.write(args[0], bytes(args[1]))
        return args[0] + args[1]
    if name == 'btlSkillHitFlags':
        return m.rng.choice(m.flag_choices) | m.rng.choice([0, 0, 0, 0x400000]) | m.rng.choice([0, 50, 100, 100, 150])
    if name == 'btlGetPassiveAffinityOverride':
        return m.rng.choice([0] * 9 + [0x10000])
    if name == 'btlEntryGetPassiveSkillIds':
        out = m.uc.reg_read(m.arm.UC_ARM_REG_R1)
        for k in range(9):
            m.w16(out + 2 * k, m.passives[k])
        return 0
    if name == 'passiveSkillLookupRecord':
        return m.passive if m.rng.random() < 0.9 else 0
    if name == 'selectionCopySupportedValue':
        m.w32(m.uc.reg_read(m.arm.UC_ARM_REG_R1), args[0] % 18)
        return 0
    if name == 'btlEntryPiercesElement':
        return m.rng.choice([0, 0, 1])
    if name == 'ailmentGetAffinitySlot':
        return {3: 9, 5: 11, 6: 12, 7: 13, 8: 14, 9: 15, 10: 16}.get(args[0], 0)
    if name == 'randomBetween':
        return m.rng.randrange(-5, 6)
    if name == 'btlGetStatStepRate':
        return m.rng.choice([0.751, 1.0, 1.0, 1.21])
    return call_battle(m, name, args)
