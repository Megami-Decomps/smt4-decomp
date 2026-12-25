"""The start of a negotiation (see tools/behave.py)."""

ARGS = 4
CALLS = {'jobIsValid': 1, 'asdDebugTrace': 0, 'asdMemoryAllocTracked': 5, 'taskCreateDraw': 0, '__aeabi_memset4': 3,
         'btlUiPanelStart': 1}
DATA = {'g_btlTalk': 4, 'g_btlUiBlock': 4, 'btlTalkJobUpdate': 4, 'btlTalkDestroy': 4}


def setup(m, rng):
    battle, unit, data = m.alloc(0x50), m.alloc(0x40), m.alloc(0x200)
    m.write(battle, rng.randbytes(0x50))
    m.w32(unit + 0x28, data)
    m.w16(data + 0x1c0, rng.getrandbits(16))
    m.talk = m.alloc(0x14c)
    m.write(m.talk, rng.randbytes(0x14c))
    return [battle, unit, rng.getrandbits(32), rng.getrandbits(32)]


def call(m, name, args):
    if name == 'asdMemoryAllocTracked':
        return m.talk
    if name == 'taskCreateDraw':        # all but the task's name, which is another string in each object
        m.log.append((name, tuple(m._args(8)[1:])))
        return 0x1234
    if name == '__aeabi_memset4':
        m.write(args[0], bytes([args[2] & 0xFF]) * args[1])
    return 0
