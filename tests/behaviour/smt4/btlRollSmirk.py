"""Smirks of both sides (see tools/behave.py)."""

from roll_state import ATTACKER, CALLS as SHARED, TARGET, call_roll, setup_rolls

ARGS = 3
RETURNS = True
CALLS = {**SHARED}


def setup(m, rng):
    setup_rolls(m, rng)
    return [rng.choice([ATTACKER, TARGET, 99]), 0, rng.randrange(4)]


def call(m, name, args):
    return call_roll(m, name, args)
