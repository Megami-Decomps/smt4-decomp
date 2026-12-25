"""Every result and every number of press turns (see tools/behave.py)."""

ARGS = 5
RETURNS = True
CALLS = {'btlGetMainState': 0, 'btlScriptUnitHasFlags': 0, 'btlQueueActionMessage': 7, 'btlQueueReflectAction': 4}
DATA = {'g_btlActionReflect': 4, 'g_btlReflectFlags': 0x48}


def setup(m, rng):
    m.state = m.alloc(0x4D00)
    m.action = m.alloc(0xA8)
    bits = rng.sample(range(64), 2)
    for i, bit in enumerate(bits):
        word = m.data['g_btlReflectFlags'] + 0x38 + 8 * i
        m.w32(word, 1 << bit & 0xFFFFFFFF)
        m.w32(word + 4, 1 << bit >> 32)
    flags = sum(1 << bit for bit in bits if rng.random() < 0.4)
    m.w32(m.state + 0x45A0, flags & 0xFFFFFFFF)
    m.w32(m.state + 0x45A4, flags >> 32)
    solid = rng.randrange(10)
    m.w16(m.state + 0x4C70, solid)
    m.w16(m.state + 0x4C72, rng.randrange(solid, 10))
    return rng.randrange(-5, 100), m.alloc(0x20), rng.randrange(30), 0, rng.randrange(2)


def call(m, name, args):
    if name == 'btlGetMainState':
        return m.state
    if name == 'btlQueueReflectAction':
        return m.action
    return m.rng.randrange(2)
