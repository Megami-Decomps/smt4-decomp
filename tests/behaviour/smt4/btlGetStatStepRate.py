"""Every buff step rate (see tools/behave.py)."""

import struct

from damage_state import ATTACKER, CALLS as SHARED, TARGET, call_battle, setup_battle

ARGS = 1
RETURNS = 'float'
CALLS = {**SHARED, 'btlUnitGet': 1}
DATA = {'g_btlScriptUnit': 4, 'DAT_00439a94': 28, 'DAT_00439ab0': 28}


def setup(m, rng):
    setup_battle(m, rng)
    m.write(m.data['DAT_00439a94'], struct.pack('<7f', 0.625, 0.714, 0.833, 1.0, 1.2, 1.4, 1.6))
    m.write(m.data['DAT_00439ab0'], struct.pack('<7f', 0.751, 0.826, 0.909, 1.0, 1.1, 1.21, 1.331))
    for entry in (m.attacker, m.target):
        for k in range(43):
            m.w16(entry + 0x72 + 2 * k, rng.choice([-1, 0, 0, 1, 3 if k < 13 else 1]))
    m.scripted = m.alloc(0x400)
    m.w32(m.scripted, rng.choice([0, 0, 0x200]))
    listed = rng.choice([ATTACKER, TARGET])
    return [rng.randrange(6, 13), float(listed)]


def call(m, name, args):
    if name == 'btlUnitGet':
        return m.scripted
    return call_battle(m, name, args)
