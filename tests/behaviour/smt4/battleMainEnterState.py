"""Main state 10, the start of either side's turn (see tools/behave.py)."""

from turn_state import ENTRIES, ENTRY, setup_turn

ARGS = 1
# Only state 10 of the main process is read so far; the other twenty-odd states make up the rest of the function.
COVERAGE = 0.1
CALLS = {'FUN_00255180': 3, 'battleGetEntryHalfword': 2, 'btlAdjustPropertyClamped': 4, 'battleInitializeTurnOrder': 1,
         'btlUiStartTurn': 6, 'btlUiEnableWidget': 0}
DATA = {'g_btlMainState': 4, 'g_btlUiBlock': 4}


def setup(m, rng):
    battle = setup_turn(m, rng)
    m.w32(m.data['g_btlUiBlock'], m.alloc(0x5500))
    record = m.alloc(0x24)
    m.w16(record + 0x22, rng.randrange(1, 4))
    for i in range(ENTRIES):
        m.w32(m.entries + ENTRY * i + 0x284, rng.choice([0, record, record]))
    m.w8(battle + 0x44B4, rng.randrange(2))
    return [10]


def call(m, name, args):
    return m.rng.randrange(-1, 3)
