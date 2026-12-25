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

## Damage

`btlCalcHpChange` works out what an action does to a target's HP and `btlCalcMpChange` to its MP; both pick one of the
ways below and call `btlCalcPhysicalDamage` or `btlCalcMagicDamage` for the usual one. The code is not byte-exact yet,
but every function named here behaves like retail's under `tools/behave.py` (scenarios in `tests/behaviour/`) unless
its source is already exact.

### Shin Megami Tensei IV

    magic skill       (power + magic x 4.5) / 3 / average hits
    physical skill    (power + (dexterity + strength / 2) x 4.5) / 3 / average hits
    sword or claw     (strength + weapon power) / 3
    gun               (dexterity + weapon power) / 3

The base is then multiplied by:

- the affinity rate (`btlGetAffinityRate`: the target's percentage and the attacker's passive skills),
- the attacker's attack step and the target's defense step (`btlGetStatStepRate`: 0.625, 0.714, 0.833, 1, 1.2, 1.4,
  1.6 for steps -3 to 3; a smirk counts as step 3; charges multiply the attack by 2.5 or 3),
- 0.8 if the attacker is an enemy,
- the action's own `powerPercent` (100 but for some demons).

The player's skill rank bonus is added here. The difficulty row and `targetTypePercent` multiply the result.

### Apocalypse

With `L` = level + 6, a demon's level counts in every attack:

    physical skill    power² x 0.001 + (0.45 L + 0.45 strength + 0.05 dexterity + 0.05 luck) x power / 100
    magic skill       power² / 150 + (0.45 L + 0.45 magic + 0.05 agility + 0.05 luck) x power / 100
    level skill       power² / 150 + L / 2 + level / 2 x power / 100       (summary.usesLevel)
    normal attack     (0.45 L + 0.45 strength + 0.05 dexterity + 0.05 luck + weapon power) / 3

A gun swaps strength and dexterity. Skills are divided by the average number of hits. The multipliers are IV's with
these differences: the side factor is 0.8 for the party and 0.6 for an enemy; attacking a higher level costs 2.5% a
level, 25% at most; a smirk is 1.2 instead of a step and the first charge 2.2; the rank bonus is a percentage, not an
addition; and the target's `damageTakenBonus` is a percentage on top.

### Difficulty

`btlGetBalanceRow` returns the current difficulty's row of a table of floats, which is the simplest thing to change in
a mod (`BattleBalanceRow`, 0x439AE8 in IV; `BattleBalanceRowA`, 0x57A6EC in Apocalypse):

| Row | IV: to enemies / to the party | Apocalypse: to enemies / to the party |
|---|---|---|
| 0 | 1.0 / 1.0 | 1.0 / 1.0 |
| 1 | 1.3 / 0.5 | 1.7 / 0.3 |
| 2 | 0.7 / 1.4 | 0.7 / 1.3 |
| 3 | - | 2.0 / 0.2 |
| 4 | - | 0.6 / 1.4 |

### After the formula

- Status bit 0x200 on the attacker takes 25% off and bit 0x80 on the target adds 25% (`battle/BtlStatusFlags.h`).
- A random 0-15 is added. In Apocalypse small damage gets less: 0-10 up to 60, 0-5 up to 40, 0-3 up to 20.
- A skill that drains HP does a third of the damage and at most 100 in IV, before the lines above. Apocalypse has no
  such cut for HP. MP drains are cut to a third in both games: at most 100 in IV, and in Apocalypse 85, or 170 with a
  smirk, where enemies are not cut at all.
- Some skills skip the formula: fixed damage, a percentage or half of the target's HP, all but one HP. In IV fixed
  damage can be multiplied by the number of elements the target nulls, repels or drains (999 at most).
- Healing of 4000 means all HP. A target with status bit 8 is healed by 1 at most.
