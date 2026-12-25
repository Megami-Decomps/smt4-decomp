"""What a finished negotiation does to the battle (see tools/behave.py)."""

from talk_state import ENTRY, setup_battle

ARGS = 2
CALLS = {'btlMainFindEntryByListedId': 2, 'btlReflectQueueSelectionMarks': 3, 'btlQueuePressTurnChange': 5,
         'FUN_002569ac': 2, 'btlEntryValuesCopy': 2}


def setup(m, rng):
    reference, unit, data = m.alloc(4), m.alloc(0xF18), m.alloc(0x1BC)
    m.w32(reference, setup_battle(m, rng))
    m.write(unit, rng.randbytes(0x30))
    m.w32(unit + 0x28, data)
    m.missing = rng.random() < 0.2
    return [reference, unit]


def call(m, name, args):
    if name == 'btlMainFindEntryByListedId':
        return 0 if m.missing else m.entries + ENTRY * args[1]
    return 0
