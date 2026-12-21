# What is it

Pokémon Stadium 1 and 2 always play with a Sleep Clause: a move that would put a Pokémon to sleep fails ("But it failed!") while any other Pokémon on the target's team is already asleep. In practice a Pokémon that put **itself** to sleep with Rest counts too.

Example: the opponent's Snorlax uses Rest and is then switched out (or, in Stadium 2, forced out with Roar or Whirlwind) while still asleep. Its teammate comes in, and your Lovely Kiss fails, because the resting Snorlax on the bench is asleep.

Pokémon Showdown's "Sleep Clause Mod", which most Gen 1 and Gen 2 play follows, only counts sleep that the opponent caused: a Pokémon asleep from its own Rest does not stop you from putting another one to sleep. Showdown keeps the cartridges' rule as a separate "Stadium Sleep Clause" ("even if the first is asleep from Rest"), which its [Gen 1] Stadium OU and [Gen 2] Stadium OU formats use.

This enhancement makes the Sleep Clause work like Showdown's: a Pokémon asleep from its own Rest is not counted. A sleep move still fails while another Pokémon on the team is asleep from a sleep move, and it still fails on a Pokémon that is already asleep or has another status, as before.

The COM opponent uses the same rule when choosing its moves: in the original it does not consider sleep moves while any of your Pokémon is asleep, so with the enhancement on it will use a sleep move on your team even when one of your Pokémon is resting.

This enhancement is ON by default. Turn it off to match the original cartridge exactly (Showdown's "Stadium Sleep Clause").

## Implementation notes (Stadium 1)

- Stadium 1 seems to have meant to leave Rest out, but the check is broken. The battle state keeps a Rest marker for each team slot (`BattleMonRuntime.roster[slot + team member * 3]` of the side's active Pokémon): Rest sets it to 2 (`BattleEffect_Heal`), and `Battle_CheckMonCanAct` counts it down with each turn of sleep, so it is non-zero while that slot sleeps from its own Rest.
- Sleep moves: `BattleEffect_Sleep` fails the move when `Battle_SleepClauseInEffect(target)` finds a team member with sleep turns (`statusCondition & 7`) whose marker is 0. It reads the marker of the targeted Pokémon's slot (`rosterIndex`) instead of the sleeping Pokémon's slot, so a resting Pokémon on the bench always counts. (The clause is skipped when `sBattleMechanicsSetting[0] == 2`, but the retail table always holds 1.)
- The COM's move scoring (effect 0x20, the sleep moves) skips the move while `BattleAI_HasCandidateStatusMask(foe, 7)` finds any Pokémon of the player's team asleep with HP left.
- Stadion (launcher: Enhancements > Battles and castle > Sleep Clause), with the option on: the clause reads each sleeping Pokémon's own marker; a sleep move that lands clears the target's marker (Haze can wake a resting Pokémon early and leave its marker set); the COM's check skips a sleeping Pokémon whose marker is set.

## Implementation notes (Stadium 2)

- Sleep moves: `BattleEffect_ApplySleep` fails the move when `func_84126F2C(target, 7)` finds a party row (status byte `+0x24`, sleep turns in bits 0-2) with HP left that is asleep. The COM's scoring, `BattlePlan_ScoreSleep`, skips the move on the same test (`func_84154B9C(target, 7)`).
- Rest (`func_8412AFE0`, move 0x9C) sets the active row's status to 3. Nothing in the status byte records the cause, and in Gen 2 only Rest (self) and sleep moves (the opponent) put a Pokémon to sleep.
- Diaulos keeps a flag per party row: set when Rest puts the row to sleep, cleared when a sleep move does, reset when a battle starts. With the option on, both checks skip a sleeping row whose flag is set. Rows that are not asleep are never counted, so a flag that outlives its sleep does no harm.
