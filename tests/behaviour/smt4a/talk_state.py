"""The negotiation the talk functions of Apocalypse work on, shared by their scenarios (see tools/behave.py)."""

ENTRY, ENTRIES, FIRST_ENEMY, END_ENEMY = 0x408, 109, 4, 54


def w64(m, at, value):
    m.w32(at, value & 0xFFFFFFFF)
    m.w32(at + 4, value >> 32)


def setup_battle(m, rng):
    battle = m.alloc(0x4CF0)
    m.write(battle, rng.randbytes(0x4CF0))
    m.entries = m.alloc(ENTRY * ENTRIES)
    m.w32(battle + 0x1FFC, m.entries)
    standing = rng.choice([0, 0.1, 0.5])
    for i in range(ENTRIES):
        entry = m.entries + ENTRY * i
        w64(m, entry, (rng.random() < standing) | (rng.random() < 0.2) << 6 |
            (0x10 if FIRST_ENEMY <= i < END_ENEMY else 8) | rng.getrandbits(8) << 40)
        m.w32(entry + 0x258, rng.randrange(1000))
        m.w32(entry + 0x25C, rng.randrange(1, 1000))
        m.w16(entry + 0x27A, rng.randrange(1, 100))
    w64(m, battle + 0x45A0, rng.choice([0, 0x200, 0x80, 0x400000, 0x20000000, 0x20000200, (1 << 64) - 1]))
    m.w16(battle + 0x2356, rng.randrange(4, 12))
    m.w32(battle + 0x2358, rng.choice([0, 1, 1, 1, 1, 2, 3]))
    m.w32(battle + 0x235C, rng.randrange(9))
    m.w32(battle + 0x2360, rng.randrange(4))
    m.w32(battle + 0x2368, rng.choice([0, 0, rng.randrange(100)]))
    return battle
