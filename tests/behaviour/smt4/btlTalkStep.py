"""One frame of a negotiation (see tools/behave.py)."""

from talk_state import setup_battle

ARGS = 1
RETURNS = True
CALLS = {'btlTalkStartLoading': 1, 'btlEffectTransitionFilesReady': 1, 'btlEffectRegisterTransitionFiles': 1,
         'btlEffectTransitionTexturesReady': 1, 'scrScriptProcessCreate': 2, 'scriptProcessSetMode': 2,
         'scrScriptProcessStartEntry': 2, 'buttonHelpSetPreset': 1, 'scrRunOpcodesStub': 1,
         'battleSelectButtonHelpPreset': 1, 'btlReflectQueueSelectionMarks': 3, 'nodeListCountActiveById': 2,
         'btlUiObjCSetActive': 2}
DATA = {'g_btlAux': 4, 'g_btlActionReflect': 4, 'g_btlUiBlock': 4}


def setup(m, rng):
    talk, m.process = m.alloc(0xCC), m.alloc(0x140)
    m.write(talk, rng.randbytes(0xCC))
    m.w32(talk, setup_battle(m, rng))
    for offset in (0x08, 0x0C, 0x14):
        m.w32(talk + offset, 0 if rng.random() < 0.15 else m.alloc(4))
    m.w32(talk + 0x10, m.process)
    m.w32(talk + 0x18, rng.randrange(-1, 7))
    m.w32(talk + 0xB8, rng.choice([0, 1, 2, 2, 3]))
    m.w8(talk + 0xC4, rng.randrange(-1, 4))
    return [talk]


def call(m, name, args):
    if name == 'scrScriptProcessCreate':
        return m.process
    if name == 'scrRunOpcodesStub':
        return m.rng.choice([0, 1, 2, 2, 2])
    if name == 'nodeListCountActiveById':
        return m.rng.choice([-1, 0, 0, 1, 3])
    return m.rng.random() < 0.8
