"""One frame of a negotiation (see tools/behave.py)."""

from talk_state import setup_battle, w64

ARGS = 1
RETURNS = True
CALLS = {'btlFindEntryBlockByMemberId': 2, 'nkmBaseGetRecord': 1, '__2sprintf': 1, 'asdLoadFileAsyncSimple': 0,
         'btlEffectLoadTransitionFiles': 1, 'btlCameraCanAdvance': 3, 'btlQueueDuplicateSuppressedAction': 3,
         'FUN_004feecc': 2, 'btlEffectTransitionFilesReady': 1, 'btlEffectRegisterTransitionFiles': 1,
         'btlEffectTransitionTexturesReady': 1, 'scrScriptProcessCreate': 2, 'scriptProcessSetMode': 2,
         'scrScriptProcessStartEntry': 2, 'buttonHelpSetPreset': 1, 'scrRunOpcodesStub': 1,
         'battleSelectButtonHelpPreset': 1, 'btlReflectQueueSelectionMarks': 3, 'chainCountIdUnflagged': 2,
         'btlUiObjCApplyVisibility': 2}
# Retail's strings; the rebuilt object has its own.
STRINGS = {'DAT_0052a9c4': b'battle/talk/talk.bf', 'DAT_0052a9d8': b'battle/talk/TalkTone%s.mbm',
           'DAT_0052a9f4': b'battle/talk/Tone%s.tbb'}
DATA = {'g_btlAux': 4, 'g_btlActionReflect': 4, 'g_btlUiBlock': 4, 'g_btlCamera': 4, 'g_btlTalk': 0x20,
        'g_btlTalkToneNames': 4 * 116, **{name: 0x20 for name in STRINGS}}


def text(m, at):
    return m.read(at, 0x40).split(b'\0')[0]


def setup(m, rng):
    talk, m.process, camera = m.alloc(0x14C), m.alloc(0x140), m.alloc(0x800)
    for name, value in STRINGS.items():
        m.write(m.data[name], value.ljust(0x20, b'\0'))
    for i in range(116):
        name = m.alloc(4)
        m.write(name, b'%03d\0' % i)
        m.w32(m.data['g_btlTalkToneNames'] + 4 * i, name)
    for offset, value in ((0x08, 1), (0x10, 0x40), (0x18, 0x20000000)):
        w64(m, m.data['g_btlTalk'] + offset, value)
    m.w32(m.data['g_btlCamera'], camera)
    m.w32(camera + 0x7CC, rng.randrange(-1, 2))
    m.write(talk, rng.randbytes(0x14C))
    m.w32(talk, setup_battle(m, rng))
    for offset in (0x08, 0x0C, 0x14):
        m.w32(talk + offset, 0 if rng.random() < 0.15 else m.alloc(4))
    m.w32(talk + 0x10, m.process)
    m.w32(talk + 0x18, rng.randrange(-1, 7))
    m.w32(talk + 0x138, rng.choice([0, 1, 2, 2, 3]))
    m.w8(talk + 0x144, rng.randrange(-1, 4))
    m.enemy, m.record = m.alloc(0x2A4), m.alloc(0xB4)
    m.w16(m.enemy + 2, rng.randrange(1, 1200))
    m.w8(m.record + 0x38, rng.randrange(116))
    return [talk]


def call(m, name, args):
    if name == 'btlFindEntryBlockByMemberId':
        return m.enemy
    if name == 'nkmBaseGetRecord':
        return m.record
    if name == '__2sprintf':
        to, form, tone = m._args(3)
        m.write(to, text(m, form).replace(b'%s', text(m, tone)) + b'\0')
        return 0
    if name == 'asdLoadFileAsyncSimple':
        path, to, option = m._args(3)
        m.log.append((name, text(m, path), to, option))
        return 0
    if name == 'scrScriptProcessCreate':
        return m.process
    if name == 'scrRunOpcodesStub':
        return m.rng.choice([0, 1, 2, 2, 2])
    if name == 'chainCountIdUnflagged':
        return m.rng.choice([-1, 0, 0, 1, 3])
    return m.rng.random() < 0.8
