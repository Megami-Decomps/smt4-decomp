"""Reflect action 30, the change of the press turns (see tools/behave.py)."""

from turn_state import setup_turn

ARGS = 1
# Only action 30 is read so far; the other fifty-odd kinds make up the rest of the function.
COVERAGE = 0.05
CALLS = {'btlShowPressTurns': 2}
DATA = {'g_btlMainState': 4}


def setup(m, rng):
    battle = setup_turn(m, rng)
    m.w32(battle + 0x44A8, rng.choice([0, 0, 0, 8]))
    action = m.alloc(0xA8)
    m.w8(action + 4, 30)
    m.w8(action + 5, rng.choice([0, 0, 0, 2]))
    m.w16(action, rng.choice([0, 0, 0, 3]))
    m.w16(action + 0x24, rng.randrange(-10, 5))
    m.w16(action + 0x26, rng.randrange(-10, 5))
    m.w32(action + 0x28, rng.randrange(2))
    context = m.alloc(0x40)
    m.w32(context, battle)
    m.w32(context + 8, action)
    return [context]
