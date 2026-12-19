# What is it

Pokémon Stadium 2 always plays with a Sleep Clause: a move that would put a Pokémon to sleep fails ("But it failed!") while any other Pokémon on the target's team is already asleep. The check looks only at the sleep status, not at where the sleep came from, so a Pokémon that put **itself** to sleep with Rest counts too.

Example: the opponent's Snorlax uses Rest and is then switched out (or forced out with Roar or Whirlwind) while still asleep. Its teammate comes in, and your Lovely Kiss fails, because the resting Snorlax on the bench is asleep.

Pokémon Showdown's "Sleep Clause Mod", which most Gen 2 play follows, only counts sleep that the opponent caused: a Pokémon asleep from its own Rest does not stop you from putting another one to sleep. Showdown keeps the cartridge's rule as a separate "Stadium Sleep Clause" ("even if the first is asleep from Rest").

This enhancement makes Stadium 2's Sleep Clause work like Showdown's: a Pokémon asleep from its own Rest is not counted. A sleep move still fails while another Pokémon on the team is asleep from a sleep move, and it still fails on a Pokémon that is already asleep or has another status, as before.

The COM opponent uses the same rule when choosing its moves: in the original it does not consider sleep moves while any of your Pokémon is asleep, so with the enhancement on it will use a sleep move on your team even when one of your Pokémon is resting.

This enhancement is ON by default. Turn it off to match the original Stadium 2 cartridge exactly (Showdown's "Stadium Sleep Clause").

## Implementation notes (Stadium 2)

- Sleep moves: `BattleEffect_ApplySleep` fails the move when `func_84126F2C(target, 7)` finds a party row (status byte `+0x24`, sleep turns in bits 0-2) with HP left that is asleep. The COM's scoring, `BattlePlan_ScoreSleep`, skips the move on the same test (`func_84154B9C(target, 7)`).
- Rest (`func_8412AFE0`, move 0x9C) sets the active row's status to 3. Nothing in the status byte records the cause, and in Gen 2 only Rest (self) and sleep moves (the opponent) put a Pokémon to sleep.
- Diaulos keeps a flag per party row: set when Rest puts the row to sleep, cleared when a sleep move does, reset when a battle starts. With the option on, both checks skip a sleeping row whose flag is set. Rows that are not asleep are never counted, so a flag that outlives its sleep does no harm.
