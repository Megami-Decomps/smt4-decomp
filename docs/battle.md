# How the battle code works

Notes for reading and changing the battle code, written as its functions become readable. Everything here is read from the
code; where only one game does something, it says so.

## Who is in the battle

The battle state (`BtlMainState`, Apocalypse `BtlMainStateA`; `btlGetMainState()`) holds 109 battle entries. An entry
(`include/battle/BtlEntry.h`, `BtlEntryA.h`) is one combatant: its flags, its raised and lowered stats, and a data block with HP,
MP, level, status bits, affinities and the action it takes next. The flags are the same in both games
(`include/battle/BtlEntryFlags.h`): active, player, demon, enemy, guest, blocked, targetable.

## Affinities

A combatant's response to an element is packed in 16 bits: the state in the top six, the percentage of damage taken in the low
ten (`include/gamedata/AffinityState.h`).

| State | Meaning |
| --- | --- |
| 0 | normal |
| 1 | null |
| 2 | weak |
| 3 | repel |
| 4 | drain |
| 5 | resist |

When several sources give a state, the strongest wins: drain, repel, null, resist, weak (`affinityShouldReplaceState`). In
Apocalypse, `btlDowngradeRandomResistance` weakens an affinity by one step: repel or drain to null, null to resist at 50%,
resist to normal at 100%, normal to weak at 125%.

## How the AI picks a target

The AI script first decides on an action, then runs one of the `scrComm_Battle_Target*` commands. Each names a rule from
`include/battle/BtlTargetRule.h` and calls `btlSelectTargetByRule`, which:

1. works out from the action (attack, skill or item) which side it is aimed at, and whether at one combatant or all;
2. marks every combatant it can reach as targetable;
3. for an action on a whole side, targets all of it and ignores the rule;
4. otherwise keeps the combatants that fit the rule and draws one at random. The lowest and highest HP and MP rules draw nothing.

The plain attack rule (`BTL_TARGET_HP_RANK`) leans towards the highest HP:

| Reachable | Highest HP | Second | Third |
| --- | --- | --- | --- |
| three or more | 35% | 35% | 30% |
| fewer, with two party members active (IV) or two reachable (Apocalypse) | 60% | 40% | |
| otherwise | at random | | |

If nobody fits a rule, the draw reads a candidate that was never set. A script has to check first that someone fits, and a port
should guard against it.

Apocalypse adds ten rules (HP lost, HP and MP percent, resist, lowest level and others) and lets `btlAiFilterCandidatesByExclusionChance`
drop candidates before the draw.
