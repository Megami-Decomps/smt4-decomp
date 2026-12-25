"""Healing of battle entries and reserve units (see tools/behave.py)."""

from damage_state import ATTACKER, CALLS as SHARED, DATA as SHARED_DATA, TARGET, call_battle, setup_battle

ARGS = 4
RETURNS = True
CALLS = {**SHARED, 'btlGetSkillHealBonus': 2, 'battleGetPassiveAffinityMultiplier': 2,
         'gameGetSlotRecord': 1, 'recordGetScaledMaximum': 1}
DATA = SHARED_DATA


def setup(m, rng):
    setup_battle(m, rng)
    percent = rng.choice([0, 0, 1, 50, 100])
    return [5, rng.choice([ATTACKER, ATTACKER, 99]), rng.choice([TARGET, TARGET, 0x70]), percent,
            float(rng.choice([0, 100, 4000, 9000]))]


def call(m, name, args):
    return call_battle(m, name, args)
