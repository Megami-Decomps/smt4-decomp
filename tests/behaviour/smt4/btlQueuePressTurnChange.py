"""Every result and every number of press turns (see tools/behave.py)."""

ARGS = 5
RETURNS = True
CALLS = {'btlGetMainState': 0, 'btlScriptUnitIsIncapacitated': 0, 'btlQueueKeyedScalarReflectAction': 7, 'btlQueueReflectAction': 4}
DATA = {'g_btlActionReflect': 4}


def setup(m, rng):
    m.state = m.alloc(0x4D00)
    m.action = m.alloc(0xA8)
    m.w32(m.state + 0x44A0, rng.choice([0, 0x400, 0x1000, 0x1400, rng.getrandbits(32)]))
    solid = rng.randrange(10)
    m.w16(m.state + 0x4968, solid)
    m.w16(m.state + 0x496A, rng.randrange(solid, 10))
    return rng.randrange(-5, 100), m.alloc(0x20), rng.randrange(28), 0, rng.randrange(2)


def call(m, name, args):
    if name == 'btlGetMainState':
        return m.state
    if name == 'btlQueueReflectAction':
        return m.action
    return m.rng.randrange(2)
