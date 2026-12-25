"""The end of an action or a turn (see tools/behave.py)."""

from turn_state import DATA as SHARED_DATA, SHARED, call_turn, setup_turn, w64

ARGS = 1
CALLS = {**SHARED, 'btlHasFilteredCommand': 1, 'btlTurnOrderAdvance': 1, 'btlSelectSourceTriggeredSkill': 2,
         'skillDataFindById': 1, 'FUN_004abba8': 2, 'jyoucyuGetTableEntry': 1, 'btlRollAilment': 2, 'FUN_004fcffc': 4,
         'btlGetStatMinimum': 1, 'btlPassTurn': 1, 'saveSlotFindSelected': 0, 'unitMapIdToCategory': 2,
         'btlQueueHelpMessage': 5}
DATA = {**SHARED_DATA, 'g_btlPartnerAttack': 4}


def setup(m, rng):
    battle = setup_turn(m, rng)
    attack = m.alloc(0x40)
    m.w32(attack + 0x18, rng.randrange(3))
    if rng.random() < 0.1:      # the joint attack's own turn end, which random flags rarely meet
        w64(m, battle + 0x45A0, 1 << 36 | (rng.randrange(2) << 12))
        w64(m, battle + 0x45A8, 0)
        m.w16(battle + 0x4C74, 0)
        m.w16(battle + 0x4C76, 0)
    m.w32(m.data['g_btlPartnerAttack'], attack)
    m.w32(battle + 0x1A8, rng.choice([0, 0, 0, 0, 0, 1, -1]))
    m.w32(battle + 0x235C, rng.choice([0, 1, 2, 3, 4]))
    m.w32(battle + 0x4D74, rng.randrange(-1, 3))
    m.w16(m.slot + 0x12C, rng.randrange(100))
    return [battle]


def call(m, name, args):
    if name == 'btlHasFilteredCommand':
        return m.rng.random() < 0.05
    if name == 'btlFindFirstEntryMatchingCategoryAndRequiredMask':
        # The function looks for the guest before it uses one: only its first answer can be "none".
        first = [entry[0] for entry in m.log].count(name) == 1
        return m.guest if m.rng.random() < 0.8 or not first else 0
    if name == 'btlSelectSourceTriggeredSkill':
        return m.rng.choice([0, -1, 5, 5, 5])
    if name == 'unitMapIdToCategory':
        return m.rng.choice([0, 1, 4])
    if name == 'btlGetStatMinimum':
        return m.rng.randrange(-3, 1)
    return call_turn(m, name, args)
