"""Whether the last enemy asks to join (see tools/behave.py)."""

from talk_state import ENTRY, setup_battle
from turn_state import MASKS, w64

ARGS = 1
RETURNS = True
CALLS = {'playerHasFlagBit': 1, 'gameDataBlocksGetSaveData': 0, 'gameFlagIsSet': 1, 'nkmEnemyFindById': 1,
         'gameDataFlagTestBit': 1, 'gameGetSlotTable': 0, 'gameSlotTableFindFree': 0, 'gameGetPlayerData': 0,
         'lcgRandomRange': 1}
DATA = {'g_btlMain': 0x230}
ALWAYS_RECRUIT = 21
LEVEL, COUNT = 0x62, 0x1CA3    # in the player's record and the slot table


def setup(m, rng):
    main = m.data['g_btlMain']
    for offset, bit in {**MASKS, 0x90: 20, 0xA0: 28, 0x220: ALWAYS_RECRUIT}.items():
        w64(m, main + offset, 1 << bit)
    battle = setup_battle(m, rng)
    w64(m, battle + 0x45A0, (rng.random() < 0.05) << 18)
    w64(m, battle + 0x45A8, (rng.random() < 0.2) << ALWAYS_RECRUIT)
    m.w16(battle + 0x2002, rng.choice([0, 1, 1, 1, 1, 1, 1, 1, 2]))
    for i in range(4, 54):      # one enemy, as the count says, or in some runs none
        w64(m, m.entries + ENTRY * i, 0x10)
    if rng.random() < 0.95:
        enemy = m.entries + ENTRY * rng.randrange(4, 54)
        w64(m, enemy, 0x11 | (rng.random() < 0.05) << 20 | (rng.random() < 0.05) << 28)
        m.w32(enemy + 0x25C, 100)
        m.w32(enemy + 0x258, rng.choice([1, 14, 15, 24, 25, 60]))
        m.w16(enemy + 0x274, rng.choice([0, 0, 0, 0, 0, 0xFF7F, 0x80]))
    m.save, m.record, m.slots, m.player = m.alloc(0x27E40), m.alloc(0xC4), m.alloc(0x2000), m.alloc(0x100)
    m.w8(m.save + 0x27E3E, rng.choice([5, 6, 6, 6, 6]))
    m.w16(m.record + 0x16, rng.choice([0, 0, 0, 0, 0xFFFD, 2]))
    m.w16(m.record + 2, rng.randrange(1, 100) | rng.choice([0, 0x8000]))
    m.owned = rng.choice([0, 3, 4, 5, 6, 7, 12, 20])
    m.w8(m.slots + COUNT, m.owned + rng.randrange(5))
    m.w16(m.player + LEVEL, rng.randrange(1, 100))
    return [battle]


def call(m, name, args):
    if name in ('playerHasFlagBit', 'gameFlagIsSet'):
        return m.rng.random() < 0.05
    if name == 'gameDataFlagTestBit':
        return m.rng.random() < 0.5
    if name == 'gameSlotTableFindFree':
        return m.owned
    if name == 'lcgRandomRange':
        return m.rng.choice([m.rng.randrange(45), m.rng.randrange(100)])
    return {'gameDataBlocksGetSaveData': m.save, 'nkmEnemyFindById': m.record, 'gameGetSlotTable': m.slots,
            'gameGetPlayerData': m.player}[name]
