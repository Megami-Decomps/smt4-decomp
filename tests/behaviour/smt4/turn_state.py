"""The battle the turn functions of IV work on, shared by their scenarios (see tools/behave.py)."""

ENTRY, ENTRIES = 0x288, 109
STATE = 0x4A58


def bits(rng, choices, chance):
    return sum(1 << bit for bit in choices if rng.random() < chance)


def setup_turn(m, rng):
    m.battle = m.alloc(STATE)
    m.write(m.battle, rng.randbytes(STATE))
    m.w32(m.data['g_btlMainState'], m.battle)
    m.w32(m.battle + 0x44A0, bits(rng, [1, 2, 4, 7, 12, 13, 14, 21, 24], rng.choice([0.1, 0.4])))
    m.w32(m.battle + 0x44A8, bits(rng, [4, 27], 0.2))
    m.entries = m.alloc(ENTRY * ENTRIES)
    m.w32(m.battle + 0x1FC0, m.entries)
    for i in range(ENTRIES):
        entry = m.entries + ENTRY * i
        flags = bits(rng, [0], 0.8 if i < 8 or i == 54 else 0.05) | bits(rng, [6], 0.2)
        flags |= 1 << (rng.choice([1, 2, 3]) if i < 4 else 5 if i == 54 else 4)
        m.w32(entry, flags)
        m.w16(entry + 8, rng.choice([-1, i, i, i, i]))
    for offset in range(0x4968, 0x4974, 2):
        m.w16(m.battle + offset, rng.choice([0, 0, 0, rng.randrange(-1, 9)]))
    return m.battle
