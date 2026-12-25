"""The value of a question the talk script asks for (see tools/behave.py)."""

ARGS = 0
CALLS = {'scrGetArg': 1, 'btlTalkGetQuestions': 1, 'dataTableGetCount': 1, 'dataTableGetEntries': 1, 'scrSetResult': 1}
DATA = {'g_btlTalk': 4}
# Not reached: the cases the compiler left for a remainder of 11 or more, which there is none of.
COVERAGE = 0.9


def setup(m, rng):
    m.table = m.alloc(0xF0 * 8)
    m.write(m.table, rng.randbytes(0xF0 * 8))
    group = rng.randrange(4)
    m.arguments = [rng.randrange(8), group, rng.randrange(37 if group else 7)]
    return []


def call(m, name, args):
    if name == 'scrGetArg':
        return m.arguments[args[0]]
    return m.table if name == 'dataTableGetEntries' else 0x1234
