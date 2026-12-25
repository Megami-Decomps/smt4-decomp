"""The demon that another one introduces (see tools/behave.py)."""

ARGS = 0
DEMONS = 1200
CALLS = {'scrGetArg': 1, 'nkmEnemyFindById': 1, 'nkmBaseGetRecord': 1, 'gameGetPlayerData': 0, 'partyHasStoredDemon': 1,
         'asdDebugTrace': 0, 'asdMemAlloc': 5, 'randBetween': 2, 'dataTable01FindByIdWithAoc': 1,
         'randNextInRange': 1, 'asdMemFree': 1, 'scrSetResult': 1}


def setup(m, rng):
    m.enemies, m.bases, m.player = m.alloc(0xa8 * (DEMONS + 1)), m.alloc(0x94 * (DEMONS + 1)), m.alloc(0x100)
    flagged, m.owned = rng.choice([0, 0.02, 0.3]), rng.choice([0.05, 0.9])
    for i in range(DEMONS + 1):
        level = rng.randrange(1, 100)
        m.w8(m.bases + 0x94 * i + 3, level)
        m.w16(m.bases + 0x94 * i, i)
        m.w8(m.enemies + 0xa8 * i + 2, level)
        m.w16(m.enemies + 0xa8 * i + 0x16, 0x400 if rng.random() < flagged else 0xfbff)
    m.introducer = rng.randrange(1, DEMONS + 1)
    introduced = rng.randrange(1, DEMONS + 1)
    m.w16(m.enemies + 0xa8 * m.introducer + 0x82, rng.choice([0, introduced, introduced]))
    if rng.random() < 0.6:
        m.w16(m.enemies + 0xa8 * introduced + 0x16, 0x400)
    m.w16(m.player + 0x76, rng.choice([rng.randrange(1, 12), rng.randrange(1, 100)]))
    m.unknown = rng.random() < 0.1
    m.candidates = m.alloc(2 * (DEMONS + 1))
    return []


def call(m, name, args):
    if name == 'scrGetArg':
        return m.introducer
    if name == 'nkmEnemyFindById':
        second = [entry[0] for entry in m.log].count(name) == 2
        return 0 if m.unknown and second else m.enemies + 0xa8 * args[0]
    if name == 'nkmBaseGetRecord':
        return m.bases + 0x94 * args[0]
    if name == 'gameGetPlayerData':
        return m.player
    if name == 'partyHasStoredDemon':
        return m.rng.random() < m.owned
    if name == 'asdMemAlloc':
        return m.candidates
    if name == 'randBetween':
        return m.rng.choice([-1, 0, 1, 5, 20])
    if name == 'randNextInRange':
        return m.rng.randrange(args[0] + 1)
    return 0
