"""What a finished negotiation does to the battle (see tools/behave.py)."""

from talk_state import ENTRY, setup_battle, w64

ARGS = 2
CALLS = {'btlMainFindEntryByListedId': 2, 'btlReflectQueueSelectionMarks': 3, 'btlQueuePressTurnChange': 5,
         'btlUnitClearRecordFields': 2}
DATA = {'g_btlAction': 0x1B8}


def setup(m, rng):
    reference, unit, data = m.alloc(4), m.alloc(0x1250), m.alloc(0x2A4)
    m.w32(reference, setup_battle(m, rng))
    for offset, value in ((0x10, 1), (0x40, 0x40), (0xE8, 0x80), (0xF8, 0x200), (0x138, 0x400000)):
        w64(m, m.data['g_btlAction'] + offset, value)
    m.write(unit, rng.randbytes(0x1250))
    m.w32(unit + 0x28, data)
    m.missing = rng.random() < 0.2
    return [reference, unit]


def call(m, name, args):
    if name == 'btlMainFindEntryByListedId':
        return 0 if m.missing or args[1] % 7 == 6 else m.entries + ENTRY * args[1]
    return 0
