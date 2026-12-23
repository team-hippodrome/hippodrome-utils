# What is it

In Pokémon Stadium 2, Mystery Gift can only ever give 256 different results for a given Game Boy save, and two of the
decorations it is meant to give, the **Tentacool Doll** and the **Pikachu Bed**, can never be received. This is a bug
in the original game ([Bulbapedia, Mystery Gift: "Pseudorandom number generator limitations"](https://bulbapedia.bulbagarden.net/wiki/Mystery_Gift#Pseudorandom_number_generator_limitations)).

## How a gift is rolled

Each visit, the game seeds its general-purpose random number generator from the console's CPU clock, then rolls two
picks. A pick is:

1. a coin flip: whether to try the decoration before the item;
2. an item: a chain of rolls from 0 to 255 (25 or more: common; otherwise 50 or more: uncommon; otherwise 50 or more:
   rare; otherwise very rare). Inside a tier, the gift comes from bits of the player's Trainer ID, plus one more roll
   for the common and uncommon tiers;
3. a decoration: the same kind of chain (thresholds 36, 72, 72). The very rare decoration tier makes a 4th roll: 154
   or more gives the Big Lapras or the Surf Pikachu Doll, 77 to 153 the Tentacool Doll, and below 77 the Tentacool Doll
   or, once Round 2 is unlocked, the Pikachu Bed.

A decoration the player does not own yet is given in place of the item.

## Why some gifts never happen

The generator is a 32-bit linear congruential generator (`x = x * 0x19660D + 0x3C6EF35F`). Every Mystery Gift roll keeps
only its **lowest 8 bits**. In a generator of this kind, the lowest 8 bits form a small generator of their own that
repeats every 256 steps and never depends on the upper bits. So the seed's lowest byte decides the whole visit: there are
only 256 possible visits. Bit 0 also simply alternates, so the coin flips are not random either.

Going through all 256 starting values gives exactly the "practical" rates in Bulbapedia's tables (items 231 common /
21 uncommon / 3 rare / 1 very rare; decorations 223 / 25 / 7 / 1). The only visit that reaches the very rare decoration
tier rolls 164 as its 4th number, so it always gives the Big Lapras or the Surf Pikachu Doll. The game has its own lines
of text for the Tentacool Doll and the Pikachu Bed, but nothing can ever roll them.

## The fix

The Mystery Gift rolls keep the **top 8 bits** of the same generator instead of the bottom 8. The top bits of a 32-bit
generator of this kind depend on the whole state and repeat only every 2^32 steps. Nothing else changes: the same
generator, seed, number of rolls, thresholds, Trainer ID bits and gift tables. Every gift becomes reachable at the rates
the thresholds were written for (Bulbapedia's "theoretical" column): items about 90.2% / 7.9% / 1.5% / 0.4%, and
decorations about 85.9% / 10.1% / 2.8% / 1.1%.

## The Unown Doll

The original game's list of Mystery Gift decorations contains the Unown Doll (between the Pikachu Bed and the Tentacool
Doll, as in Gold, Silver and Crystal's own list), but no roll ever picks it. With this enhancement it joins the very rare
decorations at about 1 pick in 256, and the very rare tier's 4th roll is split again with the other gifts kept in their
original proportions (77 / 77 / 102):

| 4th roll | Gift | Overall rate (approx.) |
|---|---|---|
| 190-255 | Big Lapras or Surf Pikachu Doll (Trainer ID bit 7) | 0.29% |
| 100-189 | Unown Doll | 0.39% (1 in 256) |
| 50-99 | Tentacool Doll | 0.22% |
| 0-49 | Tentacool Doll, or the Pikachu Bed once Round 2 is unlocked | 0.22% |

Of the two picks a visit rolls, the Unown Doll is sent to the Game Boy game like any other decoration. The other pick is
the decoration the girl keeps, and Stadium 2's save only has room for the original 36 of those, so when that pick lands
on the Unown Doll she takes the pick's item instead, as she does with a decoration she already has.

## The PIPPI and PURIN posters

Japanese Stadium 2 draws two of My Room's posters differently: they read **PIPPI** and **PURIN**, the Japanese names of
Clefairy and Jigglypuff. With this enhancement, and with a Japanese Stadium 2 ROM available, the girl can give them as
gifts of their own. The models and list pictures come from that ROM.

They get one more roll, made before the decoration chain above:

| Extra roll | Gift | Overall rate |
|---|---|---|
| 0 | PIPPI poster | 0.39% (1 in 256) |
| 1 | PURIN poster | 0.39% (1 in 256) |
| 2-255 | roll the decoration as usual | 99.2% |

So every other decoration's rate, the Unown Doll's included, is multiplied by 254/256. Without a Japanese ROM the extra
roll is not made, and the rates are the ones above.

- **In Gold, Silver and Crystal** these are the Clefairy and Jigglypuff posters. All 25 retail versions (Japanese, Korean
  and western) have the same decoration list and the same bedroom graphics for them, and the Game Boy poster has no name
  on it. The Game Boy save gets the ordinary poster and cannot tell the two versions apart.
- **The port keeps the difference**, outside the Game Boy save: for each save, which posters it has in the Japanese
  version and which of them hang in the room. My Room lists both versions, and either can be placed.
- **Already owned:** a player with the Clefairy poster can still receive PIPPI. A Japanese poster the save already has
  gives the pick's item instead.
- **The girl's own pick** takes the item instead, as with the Unown Doll.
- **If the Japanese ROM is taken away**, a placed PIPPI or PURIN is drawn as the ordinary poster, and it comes back with
  the ROM.

The Famicom and the Super Famicom are not gifts. They are the NES and the Super NES of the Game Boy games, and which
pair My Room draws is a separate setting ("My Room console").

## What stays the same

Only Mystery Gift changes. The same generator also seeds battles, the Pokémon Quiz, mini-games and other parts of the
game, so replacing it everywhere would change those too. Replacing it with a different generator only for Mystery Gift
would also work, but it gives the same result with more code.

Which rare item, rare decoration or very rare gift a player can get still depends on their Trainer ID, as in the original
game and in Gold, Silver and Crystal's own Mystery Gift. That is by design and is left alone.

This enhancement is ON by default. Turn it off to roll gifts exactly as the original cartridge does (no Unown Doll, no
Japanese posters), for example to compare
with an emulator running the original game.

## Implementation notes (Stadium 2)

- Generator: `func_8003570C` (main code, state `D_80124D50`), seeded by `func_80035700`.
- `MysteryGift_TryPrepareSelections` (fragment 88, `0x81C0034C`) seeds it from `osGetCount()` and rolls the two picks
  (`func_81C002E4`, stored in `D_81C00972` and `D_81C00976`) through `MysteryGift_RollItemIndex` and
  `MysteryGift_RollDecorationIndex`. Decoration indices 34 (Pikachu Bed, Round 2) and 36 (Tentacool Doll) of
  `D_81C008C4` are the unreachable ones.
- Unown Doll: decoration index 35 of `D_81C008C4`, reward 0x124. Stadium 2's name and rank tables in fragment 40
  (`D_88B05CF8`, `D_88B05C68`) stop at 0x123: give 0x124 the name text 52 of table 0x3C ("UNOWN DOLL", the label My
  Room's own Unown Doll entry uses), and skip it in `MysteryGift_SelectReward` (the girl's 36-slot collection).
- Fix: in those three functions, read every roll as `(u8)(func_8003570C() >> 24)` in place of `(u8)func_8003570C()`.
  Keep the number of calls the same, apart from the Japanese posters' extra roll. `MysteryGift_BuildTeam`'s `func_8003570C() % 3` already uses every bit and stays
  as it is.
- Japanese posters: the extra roll is the first call in `MysteryGift_RollDecorationIndex`, and gives decoration index 37
  (PIPPI) or 38 (PURIN), past the end of `D_81C008C4`. `MysteryGift_ReceiveReward` gives the Game Boy save the ordinary
  poster: DECOFLAG 13 (Clefairy) or 14 (Jigglypuff), room value 18 or 19. Rewards 0x125 and up are free for their names.
- Their models are files 0x13 (PIPPI) and 0x14 (PURIN) of the Japanese ROM's model archive (ROM table entry 12). The list
  pictures are in texture files 0xE7 and 0xE9 (entry 1), at the same indices as the western posters'.
- A port whose clock advances in even steps (such as a lockstep virtual clock) only seeds with even values. With the
  original low-byte rolls, that halves the 256 visits to 128 and removes the only very rare item visit. With the fix,
  the seed's parity no longer matters.
