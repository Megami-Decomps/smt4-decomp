"""Affinity rates of every state, piercing or not (see tools/behave.py)."""

from damage_state import ATTACKER, CALLS as SHARED, DATA as SHARED_DATA, TARGET, call_battle, setup_battle

ARGS = 2
RETURNS = 'float'
CALLS = {**SHARED, 'btlGetAffinity': 5, 'kindIdStore': 1, 'btlEntryPiercesElement': 2,
         'battleGetPassiveAffinityMultiplier': 2}
DATA = SHARED_DATA


def setup(m, rng):
    setup_battle(m, rng)
    summary = bytearray(m.summary)
    summary[4] = rng.choice([0, 1, 2, 3, 10, 11])
    m.summary = bytes(summary)
    m.write(m.attacker + 0x2F5, bytes(rng.choice([0, 0, 1]) for _ in range(21)))
    return [ATTACKER, TARGET]


def call(m, name, args):
    if name in ('btlSkillHitFlags', 'btlGetAffinity'):
        return m.rng.choice([0, 0x20000, 0x40000, 0x10000]) | m.rng.choice([0, 50, 100, 150])
    if name in ('btlEntryHasSkillCategory', 'btlEntryPiercesElement'):
        return m.rng.randrange(2)
    if name in ('selectionCopySupportedValue', 'kindIdStore'):
        m.w32(m.uc.reg_read(m.arm.UC_ARM_REG_R1), args[0] % 21)
        return 0
    return call_battle(m, name, args)
