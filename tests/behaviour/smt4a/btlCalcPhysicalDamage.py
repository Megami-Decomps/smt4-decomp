"""Physical skills, swords and guns between random combatants (see tools/behave.py)."""

from damage_state import ATTACKER, CALLS as SHARED, DATA, TARGET, call_battle, setup_battle

ARGS = 7
RETURNS = True
CALLS = {**SHARED, 'btlGetStatStepRate': (1, 1), 'btlGetPassiveTargetFlagRate': 2, 'btlGetBalanceRow': 0,
         'btlCalcAilmentRateScale': 2, 'btlGetSkillPowerBonus': 2, 'btlGetAffinityPowerScale': 1}


def setup(m, rng):
    setup_battle(m, rng)
    return [rng.choice([0, 5]), rng.choice([1, 2]), ATTACKER, TARGET, float(rng.randrange(400)), rng.choice([0.5, 1.0, 1.5]),
            rng.randrange(200), rng.choice([1, 3, 5]), rng.choice([1, 2])]


def call(m, name, args):
    return call_battle(m, name, args)
