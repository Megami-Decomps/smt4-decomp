"""Ailments of skills, items and normal attacks (see tools/behave.py)."""

from roll_state import ATTACKER, CALLS as SHARED, DATA, TARGET, call_roll, setup_rolls

ARGS = 4
RETURNS = True
CALLS = {**SHARED,
         'demonGetSkillAffinity': 2, 'gameFlagIsSet': 1, 'FUN_003f21ec': 1, 'lcgRandomBetween': 2,
         'playerGetSkillRank': 1, 'skillSumAffinityBonuses': 3, 'skillSumRankBonuses': 3, 'nkmBaseGetRecord': 1}


def setup(m, rng):
    setup_rolls(m, rng)
    return [m.skill_id, rng.choice([0, 0, 0, 6]), ATTACKER, TARGET]


def call(m, name, args):
    return call_roll(m, name, args)
