"""The start of either side's turn (see tools/behave.py)."""

from turn_state import DATA as SHARED_DATA, ENTRIES, ENTRY, SHARED, bits, call_turn, setup_turn

ARGS = 1
CALLS = {**SHARED, 'gameProgressIsAdvanced': 0, 'gameDataGetTableValue': 0, 'btlFindEntryValue': 2,
         'btlMainFindEntryByListedId': 2, 'btlRollGuestCutIn': 1, 'btlUiStartTurn': 6, 'FUN_004a9c84': 1,
         'FUN_002e2b38': 0, 'flagSelectVariant': 0, 'randRange': 1, 'btlReflectCreateKind44': 4, 'itemEffectPlay': 1,
         'FUN_003f0070': 1}
DATA = {**SHARED_DATA, 'DAT_00528624': 8}


def setup(m, rng):
    battle = setup_turn(m, rng)
    record = m.alloc(0x24)
    m.w8(record + 0x1F, rng.randrange(1, 4))
    for i in range(ENTRIES):
        m.w32(m.entries + ENTRY * i + 0x404, rng.choice([0, record, record]))
        m.w16(m.entries + ENTRY * i + 0x334, rng.random() < 0.01)
    for i in range(128):
        m.w32(battle + 0x45C0 + 12 * i, bits(rng, [1, 3, 4, 5], 0.3))
        m.w16(battle + 0x45C4 + 12 * i, rng.randrange(3))
    m.w32(battle + 0xAC, rng.choice([1, 2, 2, 2]))
    m.w32(battle + 0xB4, rng.choice([1, 1, 1, 2]))
    m.w32(battle + 0xF0, rng.randrange(-1, 2))
    m.w8(battle + 0x45B8, rng.randrange(2))
    m.w8(battle + 0x4E50, rng.randrange(8))
    return [battle]


def call(m, name, args):
    if name == 'btlMainFindEntryByListedId':
        return m.rng.random() < 0.9 and m.entries + ENTRY * args[1]
    if name in ('gameDataGetTableValue', 'btlFindEntryValue'):
        return m.rng.randrange(-1, 5)
    if name == 'gameFlagIsSet':
        return m.rng.random() < 0.2
    return call_turn(m, name, args)
