"""The first enemy that stands (see tools/behave.py)."""

from talk_state import setup_battle
from turn_state import MASKS, w64

ARGS = 1
RETURNS = True
CALLS = {}
DATA = {'g_btlMain': 0x230}


def setup(m, rng):
    for offset, bit in MASKS.items():
        w64(m, m.data['g_btlMain'] + offset, 1 << bit)
    return [setup_battle(m, rng)]
