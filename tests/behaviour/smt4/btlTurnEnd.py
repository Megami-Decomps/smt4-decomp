"""The end of an action or a turn (see tools/behave.py)."""

from turn_state import ENTRIES, ENTRY, setup_turn

ARGS = 1
CALLS = {'FUN_00245c78': 0, 'FUN_00246d38': 4, 'FUN_00255180': 3, 'FUN_0033b100': 2, 'FUN_003af0c4': 2,
         'FUN_003bef8c': 0, 'FUN_003ddc44': 2, 'btlAdjustPropertyClamped': 4, 'btlClearEntryStatusModifiers': 2,
         'btlGetStatMinimum': 1, 'btlHasFilteredCommand': 1, 'btlRollAilmentChance': 2, 'btlSupportVoiceChoose': 2,
         'btlTurnOrderAdvance': 1, 'btlUiEndTurn': 1, 'btlUiRefreshSlotRanks': 1, 'btlUnitGet': 0,
         'jyoucyuGetTableEntry': 1, 'questCurrentGetValue': 0}
DATA = {'g_btlMainState': 4, 'g_btlUiBlock': 4, 'g_btlScriptUnit': 4}


def setup(m, rng):
    battle = setup_turn(m, rng)
    if rng.random() < 0.05:
        m.w32(m.data['g_btlMainState'], 0)
    m.unit = m.alloc(0x100)
    m.w32(m.unit, rng.choice([0, 0, 0x80, 0x1000]))
    for i in range(ENTRIES):
        m.w16(m.entries + ENTRY * i + 0x1C6, rng.getrandbits(16) & rng.getrandbits(16))
    m.w32(battle + 0x16C, rng.choice([0, 0, 0, 0, 0, 1, -1]))
    m.w32(battle + 0x2260, rng.randrange(5))
    m.w8(battle + 0x49C4, rng.randrange(2))
    for counter in (0x44B4, 0x44B5):
        m.w8(battle + counter, rng.choice([0, 7, 253, 254, 255]))
    return [battle]


def call(m, name, args):
    if name == 'btlHasFilteredCommand':
        return m.rng.random() < 0.05
    if name == 'btlUnitGet':
        return m.rng.choice([0, m.unit, m.unit])
    return m.rng.randrange(2)
