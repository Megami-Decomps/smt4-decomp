"""The change of the press turns and the guest's cut-in (see tools/behave.py)."""

from turn_state import DATA as SHARED_DATA, setup_turn, w64

ARGS = 2
CALLS = {'btlShowPressTurns': 2, 'btlPruneTurnOrderEntries': 1}
MASKS = {0x58: 36, 0x60: 2, 0x80: 12, 0x98: 41, 0xA0: 42, 0xA8: 44, 0xC0: 3}
DATA = {**SHARED_DATA, 'g_btlActionReflect': 0xD0}


def setup(m, rng):
    battle = setup_turn(m, rng)
    for offset, bit in MASKS.items():
        w64(m, m.data['g_btlActionReflect'] + offset, 1 << bit)
    w64(m, battle + 0x45A0, sum(1 << bit for bit in (2, 12, 41, 42, 44) if rng.random() < 0.15))
    w64(m, battle + 0x45A8, (rng.random() < 0.1) << 3)
    m.w32(battle + 0x4D6C, rng.randrange(-1, 5))
    action = m.alloc(0xA8)
    m.w8(action + 4, rng.choice([0x27, 0x27, 0x27, 0x27, 0x28]))
    lost = rng.choice([1, 2, 5, 10])
    m.w16(action + 0x24, rng.randrange(-lost, 3))
    m.w16(action + 0x26, rng.randrange(-lost, 3))
    m.w32(action + 0x28, rng.randrange(2))
    context = m.alloc(4)
    m.w32(context, battle)
    return context, action
