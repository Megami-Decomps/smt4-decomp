"""A random drop of a demon, for the talk script (see tools/behave.py)."""

ARGS = 0
CALLS = {'scrGetArg': 1, 'nkmEnemyFindById': 1, 'randRange': 1, 'scrSetResult': 1}
NOT_OFFERED = 0x7B6


def setup(m, rng):
    m.record = m.alloc(0x100)
    for offset in (0x60, 0x66, 0x6C):
        m.w16(m.record + offset, rng.choice([0, NOT_OFFERED, rng.randrange(1, 0x10000)]))
    m.demon = rng.getrandbits(32)
    return []


def call(m, name, args):
    if name == 'scrGetArg':
        return m.demon
    if name == 'nkmEnemyFindById':
        return m.record
    return m.rng.randrange(args[0] + 1) if name == 'randRange' else 0
