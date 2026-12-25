"""The hand-over of a turn (see tools/behave.py)."""

from turn_state import DATA, SHARED, call_turn, setup_turn

ARGS = 1
CALLS = {**SHARED, 'btlUiEndTurn': 1, 'FUN_004fbf90': 2, 'FUN_003eafa0': 2, 'btlClearActiveCombatantActions': 2,
         'btlClearPartitionSlotFlags': 2, 'FUN_004c6294': 0}


def setup(m, rng):
    battle = setup_turn(m, rng)
    m.w32(battle + 0xAC, rng.randrange(1, 3))
    m.w32(battle + 0xB4, rng.randrange(-1, 3))
    for counter in (0x45B8, 0x45B9):
        m.w8(battle + counter, rng.choice([0, 7, 253, 254, 255]))
    m.w32(battle + 0x4CE0, rng.choice([-1, 0, 253, 254, 255, 300]))
    m.w16(battle + 0x4E4E, rng.choice([0, 253, 254, 255, 0xFFFF]))
    return [battle]


def call(m, name, args):
    return call_turn(m, name, args)
