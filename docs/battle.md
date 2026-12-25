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

Each cell is IV / Apocalypse; IV has the rows 0 to 2 only. Row 0 is 1.0 everywhere, and `-` means the game has no such
value.

| Multiplies | Row 1 | Row 2 | Row 3 | Row 4 |
|---|---|---|---|---|
| damage to enemies | 1.3 / 1.7 | 0.7 / 0.7 | - / 2.0 | - / 0.6 |
| damage to the party | 0.5 / 0.3 | 1.4 / 1.3 | - / 0.2 | - / 1.4 |
| the party's hit chance (`partyHitRate`) | 1.5 / 1.5 | 1.0 / 1.0 | - / 1.5 | - / 0.9 |
| ailments on the party (`partyAilmentRate`) | 0.5 / 0.5 | 1.5 / 1.5 | - / 0.1 | - / 1.5 |
| the party's smirks (`partySmirkRate`) | 1.5 / 1.5 | 1.0 / 1.0 | - / 1.5 | - / 1.0 |
| the enemies' smirks (`enemySmirkRate`) | 0.5 / 0.5 | 1.3 / 1.3 | - / 0.1 | - / 1.3 |
| the party's critical chance (`partyCriticalRate`) | - / 1.3 | - / 1.0 | - / 1.3 | - / 1.0 |
| instant kills on the party (`partyDeathRate`) | - / 0.3 | - / 1.0 | - / 0.1 | - / 1.0 |
| instant kills on enemies (`enemyDeathRate`) | - / 1.0 | - / 0.75 | - / 1.0 | - / 0.5 |

### After the formula

- Status bit 0x200 on the attacker takes 25% off and bit 0x80 on the target adds 25% (`battle/BtlStatusFlags.h`).
- A random 0-15 is added. In Apocalypse small damage gets less: 0-10 up to 60, 0-5 up to 40, 0-3 up to 20.
- A skill that drains HP does a third of the damage and at most 100 in IV, before the lines above. Apocalypse has no
  such cut for HP. MP drains are cut to a third in both games: at most 100 in IV, and in Apocalypse 85, or 170 with a
  smirk, where enemies are not cut at all.
- Some skills skip the formula: fixed damage, a percentage or half of the target's HP, all but one HP. In IV fixed
  damage can be multiplied by the number of elements the target nulls, repels or drains (999 at most).
- Healing of 4000 means all HP. A target with status bit 8 is healed by 1 at most.

## Hits, criticals, smirks and ailments

Four functions roll the dice of an action, `btlRollHit`, `btlRollCritical`, `btlRollSmirk` and `btlRollAilments`, with
their results in `battle/BtlRollResults.h` and `battle/BtlRolls.h`. All chances are percentages. The attacker's and
the target's stats come in as differences. In Apocalypse a difference counts in full only up to a limit; the part
beyond it is divided by the lower of the two values and multiplied by a factor (`statGapBonus`).

### Hits

    chance = (95 + 0.35 x agility difference + 0.1 x luck difference) x accuracy steps x evasion steps x accuracy

1. The affinity comes first: an attack that is repelled, drained or nulled never rolls, unless it pierces. Piercing
   does not get through repelling in IV; in Apocalypse it does.
2. Only attacks roll. An ailment skill always hits unless the target blocks one of its ailments; healing, summons and
   the like have results of their own.
3. A target with status bit 0x80, 0x100 or 0x200 cannot evade, in Apocalypse nor with 0x1000 (a daze).
4. The chance is kept within 50-98. In Apocalypse a unit of the party below level 16 then loses 10 at level 1 and
   0.625 less for each level above. `partyHitRate` multiplies the party's chance.
5. An attacker with a smirk always hits a target without one. In IV a target with a smirk is hit 15% of the time by an
   attacker without one; Apocalypse has no such rule.

`accuracy` is the weapon's or the skill's (`summary.accuracy`). The limit in Apocalypse is 50 for both stats, with the
factors 10 and 3 beyond it. The attack hits when a roll of 0-99 is not above the chance, so 98 misses one time in 100.

### Criticals and weaknesses

    chance = critical rate + 0.25 x luck difference + 1        (kept within 1-99)

- Only physical and gun attacks roll. `criticalRate` is the weapon's or the skill's; passive skills add a percentage
  of the chance (`rolls.criticalBonus`), and `partyCriticalRate` multiplies the party's in Apocalypse. Its limit for
  the luck difference is 50, with the factor 7 beyond.
- A weakness takes the place of the roll. It does not count on a target with a smirk. In IV a passive skill can hide
  the weaknesses of a target without ailments (`rolls.hidesWeakness`) from attacks that do not pierce.
- A target with a smirk never takes a critical hit from the roll.
- A smirk of the attacker raises normal attacks in IV: to 95% at least, 70% with a gun. In Apocalypse it makes every
  physical, gun and magic attack critical, before weaknesses are looked at.
- A skill of category 8 finishes a target that has the ailment it asks for, at the target's `deathRate`.

### Smirks

| | IV | Apocalypse |
|---|---|---|
| the party | 30% | 30% |
| an enemy | 40% | 40% |
| after a critical hit | 85% | 85%, or 100% with an entry flag |
| an enemy at 40% of its HP or less | 70% at least | 80% at least |

`partySmirkRate` and `enemySmirkRate` multiply the result. An enemy whose affinity to the smirk itself (ailment kind 4)
is null never smirks.

### Ailments

An ailment kind is the number of a bit in `statusFlags`; a skill can also name a group of kinds, each with a roll of
its own (`ailmentListFill`). Kind 1 is an instant kill, which uses the attack's element as its affinity.

    IV            chance = rate + 0.25 x agility difference + 0.5 x luck difference + skill bonus
    Apocalypse    chance = rate + 0.2 x agility difference + 0.4 x luck difference + skill bonus

1. If the target blocks one of the kinds, the skill inflicts nothing at all.
   A `rate` of 255 skips this and always works.
2. The chance varies by up to 5% of itself, then the target's passive skills take their percentage off
   (`rolls.ailmentResist`; not from instant kills or kinds 4 and 10, nor 2 in IV).
3. It is kept between half (a quarter in Apocalypse) and twice the rate, then multiplied by the target's affinity.
4. Apocalypse takes 35% off what an enemy's attack on several targets inflicts (`summary.targeting` is 1), and 75% off
   the party's skills made for targets with an ailment.
5. `partyAilmentRate` multiplies the chance of ailments on the party.
   Apocalypse also has the two rates for instant kills.
6. An instant kill that is neither light nor dark first has to pass the target's `deathRate`, a percentage in the
   demon's record: 0 makes a demon immune.

The limits in Apocalypse are 30 for both stats, with the factors 4 and 8 beyond. Some Apocalypse skills inflict their
ailment only with a smirk (`smirkCondition`). A daze (kind 12) does not stand beside kinds 6, 7, 8 and 11: it does not
take hold on a target with one of them and ends when one of them does.

## What an action does to a target

`btlActionApplyToTarget` is where all of the above comes together. It runs once for each target after `btlRollHit`, rolls
the rest, takes the HP off, queues what the player sees and notes what the action costs in press turns. The two games
have the same function with the same steps; the source files are laid out alike, and `tests/behaviour/` compares both
with retail.

1. **Rolls.** The affinity rate, the ailments, the ailments cured and the critical. A critical hit multiplies the
   damage by 1.5 in IV and a weakness by 1.25. Apocalypse favours the party: 1.3 and 1.2
   for its attacks, 1.1 for those of the others (`mathScaleByCategoryEnabled`, `mathScaleByCategory`). A counter is
   scaled by its passive skill (`counter.damagePercent`).
2. **The affinity's answer** (`answerAffinity`). Repelled: the action lands on its user instead, without the critical
   and with new ailment rolls. Drained: the damage heals the target. Nulled: nothing is lost. All three cut the action
   to one hit, give the target a chance to smirk and take the attacker's smirk. In Apocalypse
   an attacker that already smirks is left alone.
3. **The hits** (`applyHits`). Only the first hit of an action is critical. Ailments come with the last one, and the
   hits stop when the target falls. The damage is 99999 at most.
4. **Survival** (`surviveBlow`). A passive skill can save the target from a blow that would defeat it, instant kills
   included, once in an action.
5. **Drains.** Healing goes to the target, a share of the damage to the attacker.
6. **Stat changes** (`changeStats`). A skill whose changes are all at their limits already counts as wasted.
7. **Counters.** Only attacks that count as physical are countered, by the target first and then by its allies.
8. **The fall** (`defeatTarget`): rewards, the battle's special win conditions and its event script.

### What the action costs

Each target raises `turnResult` of the acting unit to one of these, so the worst target decides (`BtlTurnResult` in
`battle/BtlActionResult.h`):

| Value | Meaning |
|---|---|
| 0 | nothing special |
| 2 | hit a weakness |
| 3 | critical hit |
| 4 | no effect |
| 5 | missed |
| 6 | nulled |
| 7 | repelled |
| 8 | drained |

An action on one's own side counts as 0 when it is repelled, drained or nulled; in Apocalypse also when it is critical
or meets a weakness. The next section says what the numbers cost.

### Only in one of the games

- In IV one kind of quest makes the guest take a share of the damage the hero takes (`hurtGuest`).
- In Apocalypse, while game flag 0x591 is set, only enemies can fall.
- Some Apocalypse skills lower a random resistance of the target (`lowerResistance`). A combatant with property 23
  changes its weakness to another element each time it is hit on it (`moveWeakness`).
- Apocalypse has two more answers beside counters: one to normal attacks (`btlGetAttackAnswerSkill`) and one to a hit on
  a weakness, once for each target (`btlHasWeaknessAnswer`).
- Apocalypse holds everything back until the attacker's motion has run (`getMotionDelay`).

## Press turns

The side that acts has a row of icons, some of them blinking. The battle keeps two numbers for it (`pressTurns` in
`battle/btlMain.h`): `solid`, the icons that do not blink, and `total`, all of them. It keeps the pair three times: the
real one, the one the UI shows (`shownSolid`, `shownTotal`) and the one the turn began with (`startSolid`, `startTotal`).

### What costs and gives icons

`btlQueuePressTurnChange` turns a `BtlTurnResult` into a change of the two numbers and queues it, so that it happens in
step with what the player sees. "One icon" below is a blinking one while there is any, otherwise a solid one.

| Value | When | Change |
|---|---|---|
| 0, 4 | a normal action; no effect; a turn skipped because of an ailment | loses one icon |
| 1 | pass | loses a blinking icon, or makes a solid one blink |
| 11 | command kind 9 | the same |
| 2, 3 | weakness, critical hit | makes a solid icon blink, or loses a blinking one when none is solid |
| 5, 6 | missed, nulled | loses two icons |
| 7, 8 | repelled, drained | loses all |
| 12 | a talk ends | loses one icon |
| 14 | a talk fails | loses all |
| 15 | an attempt to escape | loses all |
| 16 to 19 | a skill or script gives 1 to 4 icons | adds blinking icons |
| 20 to 23 | a skill or script takes 1 to 4 icons | loses blinking icons first, then solid ones |
| 24 | only Apocalypse | makes a blinking icon solid, or adds a solid one when none blinks |
| 25 | only Apocalypse | adds 8 solid icons |

- Pass and weakness differ: with two solid icons and one blinking, a pass uses up the blinking one, while a weakness
  makes a second one blink.
- 5 and 6 cost three icons while a battle flag is set (IV `battleFlags` 0x400, Apocalypse bit 10).
- There are never more than nine icons.
- Losing icons through 5 to 8, 14, 15 and 21 to 23 shows a message. In Apocalypse 20 does too.
- A skill can give or take icons of its own (`extraTurns` in the acting unit). That change is queued after the one for
  the action itself.
- The battle editor has a switch that makes actions free (flag 8 of its options).

### A side's turn

The turn starts in main state 10 in IV (`startTurn` in `battleMainEnterState.cpp`) and in `btlTurnStart` in Apocalypse:

- The party gets one icon for each member standing, the hero included. Each enemy standing gives as many as its record
  says (`pressTurns`, a halfword at 0x22 in IV, a byte at 0x1F in Apocalypse), so one boss can have several.
- What lasts "until the next turn" ends here for the side that starts.
- The turn order is built, unless something has set it already.

After each action `btlTurnEnd` looks at the icons the UI shows. While any is left, the next one in the order acts
(`btlTurnOrderAdvance`, which starts over at the end of the order). When none is left, the side's combatants may recover
from their ailments, the ailments' turns are counted, and the other side's turn starts.

In both games the guest may act between the party's turn and the enemies'.

### Only in Apocalypse

- Skills can add icons to every turn of the party (`bonusPressTurns`), up to eight icons in all.
- While game flag 0x590 is set, the party's next turn has eight icons. The flag is cleared then.
- The enemies can get more in the part of the game `gameProgressIsAdvanced` tests for: half of a number from the save
  data, up to six icons in all.
- The guest can cut in during the party's turn. When the turn starts, `btlRollGuestCutIn` rolls the guest's chance and
  then after how many icons it happens: one (40%), two (30%), three (20%) or four (10%). An action that takes four or
  more icons at once and ends the turn cancels it. The cut-in costs no icons.
- After the party's turn the partners can attack together instead of the guest (`g_btlPartnerAttack`).
- At the end of the enemies' turn the guest may answer with a skill (`btlSelectSourceTriggeredSkill`).
- A smirk may end at the end of both sides' turns, for everyone. In IV the turn's end does not touch it.

## Negotiation

What a demon says, what it asks for and what an answer does is not in the game's code. A script decides it,
`battle/talk/talk.bf`, which is a game file and not part of this project. The code loads the script and its tables, runs
it, gives it commands to look things up with, and then makes the battle act on the result. Changing how demons
negotiate therefore mostly means changing `talk.bf` and the tables. The code sets the limits below.

### From the command to the result

`btlTalkCreate` opens a talk between the acting unit and the enemy it chose. A task then calls `btlTalkStep` every frame
(`BtlTalk` in `battle/btlTalk.h`):

1. Load the files. The demon's record names its tone (`talkTone`), which picks the questions
   (`battle/talk/Tone%s.tbb`) and the messages (`battle/talk/TalkTone%s.mbm`). In IV a record can name another tone for
   the questions alone (`talkAlternate`, 99 for none).
2. Start entry 0 of the script once everything has arrived.
3. Run the script to its end. It can change to another tone's messages on the way (`scrComm_Talk_LoadTone`).
4. Take over the result the script left with `scrComm_Talk_SetResult`, and wait for the queued effects.

`btlTalkApplyResult` then acts on the three numbers of the result:

| Outcome | What happens |
|---|---|
| 1 | the battle goes on; the event below says what it costs, and with target 2 the demon talked to leaves |
| 2 | every enemy leaves |
| 3 | the unit's action turns into an escape, which always works |

| Event | Turn result | Cost |
|---|---|---|
| 1 | 12 | one icon |
| 2 | 5 | two icons, as a miss |
| 3 | 3 | makes a solid icon blink, as a critical hit |
| 4 | 14 | all icons |
| 7 | | none, the same unit acts again |

A demon that joins is added by the script itself (`scrComm_Party_AddDemon`); target 2 only takes it out of the battle.
The battle also remembers the highest level among the enemies talked to (`talkResult.highestLevel`).

### What the script can ask for

The commands have the same numbers in both games (`g_scrCommandTable`). Names that end in a table number or a letter
are lookups whose meaning only the script knows.

| Number | Command | What it does |
|---|---|---|
| 0x118, 0x119, 0x214 | `Talk_PickEnemyDrop`, `_GetEnemyMoney`, `_GetEnemyExperience` | a random drop of the demon, its money, what the talk pays in experience (Apocalypse: a quarter of the demon's experience) |
| 0x11D, 0x11E, 0x122, 0x219 | `Talk_GetEnemyFlagA` to `D` | four flags of its record |
| 0x120, 0x121 | `Talk_GetEnemyValueA`, `B` | two values of its record |
| 0x11F | `Talk_PickIntroducedDemon` | the demon that one the player has already sends instead |
| 0x129 | `Talk_PickStandIn` | another enemy of the battle that may join instead |
| 0x213 | `Talk_PickPartyDemon` | a random demon of the player's |
| 0x123, 0x205 | `Talk_ShowMessage`, `_LoadTone` | shows a message, changes the tone |
| 0x126 | `Talk_SetResult` | the result: target, event, outcome |
| 0x12B to 0x133, 0x136 to 0x138 | `Talk_GetTable...`, `_RollTable...`, `_PickTable...` | values and rolls from `battle/talk/TalkBaseData.tbb` (`battle/Talk/TalkBaseData.h` lists its sections) |
| 0x134, 0x135 | `Talk_PickQuestion`, `_GetQuestionValue` | a random question of the tone, and its values |
| 0x139 | `Talk_RemoveEnemy` | takes an enemy out of the battle |
| 0x1FF to 0x201 | `Party_HasStockRoom`, `_HasStoredDemon`, `_AddDemon` | the player's stock |
| 0x206 to 0x20E | `Party_GetMoney`, `Message_...Money`, `Item_...Count` | money and items |

Some rules are in these commands and not in the script:

- **Introduced demon.** The one the record names (`introducedId`), if it may be introduced, the hero's level is high
  enough for it and the player does not have it. Otherwise a random demon that may be introduced and that the player
  does not have. Its level is at most the lower of the hero's and the introducer's, and at least half of that or 10
  less, whichever reaches lower. If the random number for the level comes out at 0 or less, there is none.
- **Stand-in.** An enemy that stands, is a different demon, is no stronger than the one talked to, is not owned yet and
  has the flag for it. In Apocalypse, once the demon talked to is in the compendium, nine tries in ten find nobody.
- **Questions.** A question counts if it is enabled and its game flag is set or it needs none. In Apocalypse the script
  asks for a category, and a question of category 6 counts twice in category 0.
- **Questions can repeat.** The code has a list of the questions asked already and skips those, but
  `scrComm_Talk_PickQuestion` marks a question with -1, which is also the value for "not asked". So the list never
  excludes anything. Writing another value there, 1 for example, would make it work. When no question is left, the
  command returns -1 and writes to the word before the list, which is `actionArg`. A port should skip that write.

### Only in Apocalypse: the last enemy asks to join

`battleTryRecruitEnemy` lets the last enemy offer itself. It needs all of these:

- the hero is alive (flag 1 of the player's state is clear);
- the battle is not worth a fixed score, and game flag 0x416 is clear;
- six battles or more since an enemy last asked (`battlesSinceRecruit` in the save data counts to 6);
- exactly one enemy is left, its record does not rule it out, and it has not been asked yet;
- its HP are below 15%, or 25% with app 0x3E.

Each enemy gets a single roll. The chance depends on how many demons the player owns:

| Owned | Chance |
|---|---|
| 0 to 3 | 15% |
| 4 | 25% |
| 5 | 20% |
| 6 | 15% |
| 7 or more | 5% plus half of what the hero's level is above the enemy's, from 0% to 15%, or to 10% with fewer than three free slots |

App 0x3E adds 20. The roll passes when a number from 0 to 99 is not above the chance, so the real chance is one point
higher than the table says. A debug marker (bit 21 of the battle editor's options) skips the count of battles, the game
flag, the HP and the roll.
