"""Hit results of attacks and skills, against every affinity (see tools/behave.py)."""

from roll_state import ATTACKER, CALLS as SHARED, DATA, TARGET, call_roll, setup_rolls

ARGS = 8
RETURNS = True
CALLS = {**SHARED}


def setup(m, rng):
    setup_rolls(m, rng)
    pierced = m.alloc(4)
    kind = rng.choice([1, 1, 2, 2, 2, 2, 2, 8, rng.randrange(17)])
    skill = rng.choice([0xFFFF, *[m.skill_id] * 15])
    return [skill, 0, kind, ATTACKER, TARGET, rng.choice([0, 0, 0, 1]), rng.randrange(2), pierced]


def call(m, name, args):
    return call_roll(m, name, args)
