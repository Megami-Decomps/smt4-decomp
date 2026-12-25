"""The negotiation the talk functions of IV work on, shared by their scenarios (see tools/behave.py)."""

ENTRY, ENTRIES, FIRST_ENEMY, END_ENEMY = 0x288, 109, 4, 54


def setup_battle(m, rng):
    battle = m.alloc(0x4A58)
    m.write(battle, rng.randbytes(0x4A58))
    m.entries = m.alloc(ENTRY * ENTRIES)
    m.w32(battle + 0x1FC0, m.entries)
    standing = rng.choice([0, 0.1, 0.5])
    for i in range(ENTRIES):
        entry = m.entries + ENTRY * i
        m.w32(entry, (rng.random() < standing) | (rng.random() < 0.2) << 6 | (0x10 if FIRST_ENEMY <= i < END_ENEMY else 8))
        m.w16(entry + 0x1CC, rng.randrange(1, 100))
    m.w32(battle + 0x44A0, rng.choice([0, 0x200, 0x80, 0x400000, 0x20000000, 0x20000200, 0xFFFFFFFF]))
    m.w16(battle + 0x225A, rng.randrange(4, 12))
    m.w32(battle + 0x225C, rng.choice([0, 1, 1, 1, 1, 2, 3]))
    m.w32(battle + 0x2260, rng.randrange(9))
    m.w32(battle + 0x2264, rng.randrange(4))
    m.w32(battle + 0x226C, rng.choice([0, 0, rng.randrange(100)]))
    return battle

