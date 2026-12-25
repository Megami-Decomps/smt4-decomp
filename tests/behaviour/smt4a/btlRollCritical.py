"""Criticals, weaknesses and finishing skills (see tools/behave.py)."""

from roll_state import ATTACKER, CALLS as SHARED, DATA, TARGET, call_roll, setup_rolls

ARGS = 7
RETURNS = True
CALLS = {**SHARED,
         'mapCategoryToDestinationGroup': 1, 'counterIncrementSaturating': 3}


def setup(m, rng):
    setup_rolls(m, rng)
    return [m.skill_id, 0, rng.choice([0, 0, 0, 6]), ATTACKER, rng.choice([TARGET] * 19 + [99]), rng.randrange(2),
            rng.choice([0, 0, 1])]


def call(m, name, args):
    return call_roll(m, name, args)
