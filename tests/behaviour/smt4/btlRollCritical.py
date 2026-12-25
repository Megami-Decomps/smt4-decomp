"""Criticals, weaknesses and finishing skills (see tools/behave.py)."""

from roll_state import ATTACKER, CALLS as SHARED, TARGET, call_roll, setup_rolls

ARGS = 6
RETURNS = True
CALLS = {**SHARED, 'mapCategoryToDestinationGroup': 1}


def setup(m, rng):
    setup_rolls(m, rng)
    return [m.skill_id, 0, rng.choice([0, 0, 0, 6]), ATTACKER, TARGET, rng.randrange(2)]


def call(m, name, args):
    return call_roll(m, name, args)
