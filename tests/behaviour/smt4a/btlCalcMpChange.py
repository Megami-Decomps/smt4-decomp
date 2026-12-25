"""Every way an action changes MP (see tools/behave.py)."""

from damage_state import ATTACKER, CALLS as SHARED, DATA, RESERVE, TARGET, call_battle, setup_battle

ARGS = 6
RETURNS = True
CALLS = {**SHARED, 'btlCalcMagicDamage': (5, 2), 'itemTableGetItemRecord': 1, 'gameGetSlotRecord': 1,
         'bitsAt60Test': 2, 'lcgRandomRange': 1, 'flagsCountSelectedBits': 1, 'demonGetSkillAffinity': 2}


def setup(m, rng):
    setup_battle(m, rng)
    skill, item = rng.choice([(5, 0), (5, 0), (5, 0), (0, 9), (0, 9), (0, 0)])
    target = TARGET
    if not skill and item:
        target = rng.choice([TARGET, RESERVE + 2])
    return [0 if target != TARGET else rng.randrange(2), skill, 11, item, rng.choice([0.5, 1.0, 1.25]), ATTACKER, target]


def call(m, name, args):
    return call_battle(m, name, args)
