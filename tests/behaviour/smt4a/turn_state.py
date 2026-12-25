"""The battle the turn functions of Apocalypse work on, shared by their scenarios (see tools/behave.py)."""

ENTRY, ENTRIES, GUEST = 0x408, 109, 54
# The bit each flag mask of g_btlMain holds (smt4a/include/battle/BtlMainMasks.h).
MASKS = {0x58: 0, 0x60: 1, 0x68: 3, 0x70: 4, 0x78: 5, 0x80: 6, 0xB0: 39, 0xC8: 1, 0xD0: 2, 0xE0: 4, 0xF0: 7, 0x100: 9,
         0x108: 12, 0x110: 13, 0x118: 14, 0x120: 15, 0x130: 18, 0x140: 21, 0x150: 24, 0x190: 36, 0x198: 37, 0x1A0: 38,
         0x1A8: 39, 0x1B0: 40, 0x1B8: 44, 0x1C0: 45, 0x1C8: 47, 0x1D0: 48, 0x1E0: 50, 0x1F0: 4, 0x228: 27}
ENEMY_TURN = 2
STATE_BITS = sorted({bit for offset, bit in MASKS.items() if 0xC0 <= offset < 0x1F0})
DATA = {'g_btlMain': 0x230, 'g_btlUiBlock': 4, 'g_btlScriptUnit': 4,
        **{f'DAT_{0x573920 + at + half:08x}': ('g_btlMain', at + half) for at in MASKS for half in (0, 4)}}
# Calls that several of the functions make.
SHARED = {'btlUnitGet': 0, 'hasFlag80Or1000': 0, 'btlFindFirstEntryMatchingCategoryAndRequiredMask': 1,
          'btlSlotSetStoreValue': 3, 'btlAdjustPropertyClamped': 4, 'gameFlagIsSet': 1, 'gameFlagSetValue': 3,
          'btlAiBuildTurnOrder': 1, 'btlUiIdsRefresh': 1, 'FUN_003e48bc': 0, 'FUN_003e4978': 0}


def w64(m, at, value):
    m.w32(at, value & 0xFFFFFFFF)
    m.w32(at + 4, value >> 32)


def bits(rng, choices, chance):
    return sum(1 << bit for bit in choices if rng.random() < chance)


def setup_turn(m, rng):
    m.battle = m.alloc(0x4E64)
    m.write(m.battle, rng.randbytes(0x4E64))
    main = m.data['g_btlMain']
    for offset, bit in MASKS.items():
        w64(m, main + offset, 1 << bit)
    m.process = m.alloc(0x100)
    m.w32(main, rng.choice([0, m.process, m.process, m.process]))
    w64(m, m.battle + 0x45A0, bits(rng, STATE_BITS, rng.choice([0, 0.05, 0.3])) & ~4 | rng.choice([0, 1 << ENEMY_TURN]))
    w64(m, m.battle + 0x45A8, bits(rng, [4, 27], 0.2))
    m.entries = m.alloc(ENTRY * ENTRIES)
    m.w32(m.battle + 0x1FFC, m.entries)
    for i in range(ENTRIES):
        entry = m.entries + ENTRY * i
        chance = 0.8 if i < 8 or i == GUEST else 0.05
        flags = bits(rng, [0], chance) | bits(rng, [6, 39], 0.2)
        flags |= 1 << (rng.choice([1, 3]) if i < 4 else 5 if i == GUEST else 4)
        w64(m, entry, flags)
        m.w16(entry + 8, rng.choice([-1, i, i, i, i, i]))
        m.w16(entry + 0x6E, i)
        m.w32(entry + 0x274, rng.getrandbits(32) & rng.getrandbits(32))
        m.write(entry + 0x2F5, rng.randbytes(21))
    m.guest = m.entries + ENTRY * GUEST
    m.slot = m.alloc(0x200)
    m.w32(m.guest + 0x400, rng.choice([0, m.slot, m.slot, m.slot]))
    m.w8(m.battle + 0x4CD0, rng.choice([0, 1, 1]))
    for offset in range(0x4C70, 0x4C7C, 2):
        m.w16(m.battle + offset, rng.choice([0, 0, 0, rng.randrange(-1, 9)]))
    return m.battle


def call_turn(m, name, args):
    if name in ('btlUnitGet', 'hasFlag80Or1000'):
        return m.rng.random() < 0.4
    if name == 'btlFindFirstEntryMatchingCategoryAndRequiredMask':
        return m.guest
    return m.rng.randrange(2)
