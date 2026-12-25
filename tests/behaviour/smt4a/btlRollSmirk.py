"""Smirks of both sides (see tools/behave.py)."""

from roll_state import ATTACKER, CALLS as SHARED, DATA, TARGET, call_roll, setup_rolls, w64

ARGS = 3
RETURNS = True
CALLS = {**SHARED, 'gameFlagIsSet': 1}


def setup(m, rng):
    setup_rolls(m, rng)
    m.w8(m.state + 0x4E44, rng.randrange(2))
    for at, value in ((0xF0, 0x8000000), (0x90, 0x8000000000), (0x80, 0x2000000000)):
        w64(m, m.data['g_btlSkillResponseMasks'] + at, value)
    kind = rng.choice([2, 8, 0x10, 0x20])
    w64(m, m.attacker, 1 | kind | rng.choice([0, 0x8000000000]) | rng.choice([0, 0x2000000000]))
    m.w32(m.attacker + 0x110, rng.choice([0, 0, 1]))
    m.w16(m.attacker + 0x2CA, rng.choice([1, 0, 0, 2]) << 10)
    return [rng.choice([ATTACKER, ATTACKER, ATTACKER, 99]), rng.randrange(4), rng.randrange(3)]


def call(m, name, args):
    if name == 'gameFlagIsSet':
        return int(m.rng.random() < 0.1)
    return call_roll(m, name, args)
