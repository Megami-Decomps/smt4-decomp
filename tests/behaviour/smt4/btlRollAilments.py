"""Ailments of skills, items and normal attacks (see tools/behave.py)."""

from roll_state import ATTACKER, CALLS as SHARED, TARGET, call_roll, setup_rolls

ARGS = 7
RETURNS = True
CALLS = {**SHARED, 'randomBetween': 2, 'FUN_003bf554': 1}


def setup(m, rng):
    setup_rolls(m, rng)
    return [m.skill_id, 0, rng.choice([0, 0, 0, 6]), 1.0, ATTACKER, TARGET, 0]


def call(m, name, args):
    return call_roll(m, name, args)
