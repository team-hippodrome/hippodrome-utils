# What is it

In Pokémon Stadium 2, when Future Sight lands at the end of a turn, the Focus Band check does not look at the item the target is holding. It looks at the item held by the target of the **last move used that turn**.

Stadium 2's battle engine copies the attacker's and the defender's held items into two scratch slots before each move runs, and the Focus Band check reads the defender's slot. The end-of-turn Future Sight hit sets up who is attacking whom but never refreshes those slots, so they still hold the items from the last move of the turn.

Example: Alakazam uses Thief to steal Wobbuffet's Focus Band. Later, on the turn Alakazam's Future Sight lands, Wobbuffet moves last and attacks Alakazam. The defender slot now holds Alakazam's item, the stolen Focus Band. When Future Sight hits Wobbuffet, the game treats that band as Wobbuffet's, and Wobbuffet can hang on with a Focus Band it no longer holds. The reverse also happens: a Pokémon that does hold a Focus Band can be denied its roll because the last move's defender held something else.

Pokémon Gold, Silver and Crystal do not have this bug. Their Focus Band check (`BattleCommand_ApplyDamage` in pret's pokecrystal/pokegold) reads the target's current held item every time, and Future Sight's end-of-turn hit runs through the same move routine.

This enhancement refreshes the held-item slots for the Future Sight hit, so the Focus Band check (and any other held-item check made during that hit) uses the items the attacker and target actually hold, as in Gold, Silver and Crystal. The Focus Band's chance is unchanged (30/256 per hit).

This enhancement is ON by default. Turn it off to match the original Stadium 2 cartridge exactly, for example in competitive play that follows cartridge behaviour.

## Implementation notes (Stadium 2)

- Held-item cache: `D_841951C5` (attacker) / `D_841951C6` (defender), set only in `Battle_RunSideCommandSequence` from each active party row's item byte.
- `Battle_ResolveFutureSight` sets the attacker/defender sides but not the item cache (or the item-name text slot 42 that the Focus Band message uses).
- Fix: in `Battle_ResolveFutureSight`, after setting the sides, reload both cache bytes and text slot 42 from the active rows, as `Battle_RunSideCommandSequence` does.
