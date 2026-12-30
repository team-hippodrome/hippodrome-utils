# What it is
All Stadium Cups have a min and max level requirement for pokemon to be entered. There is no way to level down a pokemon passed the level for a cup, which can be quite annoying, nor is there a way to level up a pokemon to participate in a cup. This enhancement allows for that while preventing illegal strategies.

This enhancement never modifies the save data of the pokemon, nor does it change the stat exp or DVs of the pokemon.

## Leveling up
Leveling up Pokemon is straight forward: simply modify the Pokemon's level at selection

## Leveling Down
Pokemon can only level down to the level in the table below. They cannot be leveled down if they know moves they learn by level up at a level higher than the level they are attempting to level down to. A warning should identify the move(s) that prevent leveling down in such a case.

For cups that have a total level cap, the level down is set to the maximum of:
- The Pokemon's minimum obtainable level
- the smallest number such that `number_of_pokemon_pickable * level <= level cap`. For 155 level cap tournaments like Poke cup, that would be 51.

## Minimum Obtainable Levels for Every Gen I & Gen II Pokémon (With Tradebacks)

This table lists the lowest legitimate level at which each of the 251 Pokémon (#001–#251) can be obtained across **Pokémon Red, Blue, Yellow, Gold, Silver, and Crystal** using Time Capsule tradebacks.

### Rules & Notes

- **Gen II Breeding:** Breedable Pokémon hatch from Eggs at **Lv. 5**, setting a ceiling of Lv. 5 for all breedable base forms.
- **Non-Level Evolutions:** Evolution Stones and Trade evolutions preserve the pre-evolution's level (e.g., Lv. 3 Pikachu → Lv. 3 Raichu; Lv. 3 Onix → Lv. 3 Steelix). Friendship evolutions require a level-up (+1 level from the pre-evolution's minimum, e.g., Lv. 5 Cleffa → Lv. 6 Clefairy).
- **In-Game Trades:** In Generations I and II, in-game trade Pokémon match the exact level of the Pokémon traded to the NPC.
- **Version Key:** `R` = Red, `B` = Blue, `Y` = Yellow, `G` = Gold, `S` = Silver, `C` = Crystal, `JP B` = Japanese Blue (four lower levels exclusive to Japanese Blue trades are noted inline).
- **Exclusions:** Glitches are excluded. Official event-only Mythicals are marked with `*`.

### Complete Table (#001–#251)

| # | Pokémon | Min. Lv. | How to Obtain (Lowest Level) |
| :--- | :--- | :---: | :--- |
| 001 | Bulbasaur | 5 | Starter (RGBY) or Gen II Egg |
| 002 | Ivysaur | 16 | Evolve Bulbasaur |
| 003 | Venusaur | 32 | Evolve Ivysaur |
| 004 | Charmander | 5 | Starter (RGBY) or Gen II Egg |
| 005 | Charmeleon | 16 | Evolve Charmander |
| 006 | Charizard | 36 | Evolve Charmeleon |
| 007 | Squirtle | 5 | Starter (RGBY) or Gen II Egg |
| 008 | Wartortle | 16 | Evolve Squirtle |
| 009 | Blastoise | 36 | Evolve Wartortle |
| 010 | Caterpie | 3 | Wild (RBY Viridian Forest/Rt. 2; GC Rts. 2, 30, 31) |
| 011 | Metapod | 4 | Wild (RBY Viridian Forest; G Rts. 30, 31) |
| 012 | Butterfree | 7 | Wild (GC Rt. 2, morning) |
| 013 | Weedle | 3 | Wild (RBY Viridian Forest/Rt. 2; SC Rts. 2, 30, 31) |
| 014 | Kakuna | 4 | Wild (RB Viridian Forest; S Rts. 30, 31) |
| 015 | Beedrill | 7 | Wild (S Rt. 2, morning) |
| 016 | Pidgey | 2 | Wild (RBY/GSC Rts. 1, 2; GSC Rts. 29–31, 36) |
| 017 | Pidgeotto | 7 | Wild (GSC Rt. 2) |
| 018 | Pidgeot | 36 | Evolve Pidgeotto |
| 019 | Rattata | 2 | Wild (RBY/GSC Rts. 1, 22; GSC Rts. 29–32, 46, Union Cave) |
| 020 | Raticate | 6 | Wild (C Rt. 1, night) |
| 021 | Spearow | 2 | Wild (Y Rt. 22; GSC Rts. 22, 46) |
| 022 | Fearow | 7 | Wild (GSC Rt. 22, morning/day) |
| 023 | Ekans | 4 | Wild (SC Rt. 32) |
| 024 | Arbok | 10 | Wild (SC Rt. 4) |
| 025 | Pikachu | 3 | Wild (RB Viridian Forest) |
| 026 | Raichu | 3 | Thunder Stone on Lv. 3 Pikachu |
| 027 | Sandshrew | 5 | Gen II Egg |
| 028 | Sandslash | 10 | Wild (G Mt. Moon) |
| 029 | Nidoran♀ | 2 | Wild (BY Rts. 2, 22) |
| 030 | Nidorina | 16 | Evolve Nidoran♀ |
| 031 | Nidoqueen | 16 | Moon Stone on Lv. 16 Nidorina |
| 032 | Nidoran♂ | 2 | Wild (RY Rts. 2, 22) |
| 033 | Nidorino | 16 | Evolve Nidoran♂ |
| 034 | Nidoking | 16 | Moon Stone on Lv. 16 Nidorino |
| 035 | Clefairy | 6 | Friendship level-up from Lv. 5 hatched Cleffa |
| 036 | Clefable | 6 | Moon Stone on Lv. 6 Clefairy |
| 037 | Vulpix | 5 | Gen II Egg |
| 038 | Ninetales | 5 | Fire Stone on Lv. 5 Vulpix |
| 039 | Jigglypuff | 3 | Wild (RB Rt. 3; GS Rt. 46) |
| 040 | Wigglytuff | 3 | Moon Stone on Lv. 3 Jigglypuff |
| 041 | Zubat | 3 | Wild (GSC Rts. 30, 32, 33, Dark Cave) |
| 042 | Golbat | 13 | Wild (C Mt. Mortar 1F entrance) |
| 043 | Oddish | 5 | Gen II Egg |
| 044 | Gloom | 14 | Wild (C Rt. 24, night) |
| 045 | Vileplume | 14 | Leaf Stone on Lv. 14 Gloom |
| 046 | Paras | 5 | Gen II Egg |
| 047 | Parasect | 5 | In-game trade (Y Rt. 18 for Lv. 5 hatched Tangela) |
| 048 | Venonat | 5 | Gen II Egg |
| 049 | Venomoth | 10 | Wild (GS Rts. 24, 25, night) |
| 050 | Diglett | 5 | Gen II Egg |
| 051 | Dugtrio | 5 | In-game trade (Y Rt. 11 for Lv. 5 hatched Lickitung) |
| 052 | Meowth | 5 | Gen II Egg |
| 053 | Persian | 18 | Wild (C Rt. 7, night) |
| 054 | Psyduck | 5 | Gen II Egg |
| 055 | Golduck | 10 | Wild (GSC Rt. 6, Ilex Forest via Surf) |
| 056 | Mankey | 3 | Wild (Y Rt. 22) |
| 057 | Primeape | 15 | Wild (G Rt. 9) |
| 058 | Growlithe | 5 | Gen II Egg |
| 059 | Arcanine | 5 | Fire Stone on Lv. 5 Growlithe |
| 060 | Poliwag | 3 (2 JP B) | Wild (GSC Rts. 22, 30, 31); JP B Underground Path trade for Lv. 2 Rattata |
| 061 | Poliwhirl | 10 | Wild (GSC Rt. 22 via Surf) |
| 062 | Poliwrath | 10 | Water Stone on Lv. 10 Poliwhirl |
| 063 | Abra | 5 | Gen II Egg |
| 064 | Kadabra | 15 | Wild (GS Rt. 8) |
| 065 | Alakazam | 15 | Trade Lv. 15 Kadabra |
| 066 | Machop | 5 | Gen II Egg |
| 067 | Machoke | 14 | Wild (GS Rock Tunnel 1F) |
| 068 | Machamp | 5 | In-game trade (Y Rt. 5 for Lv. 5 hatched Cubone; evolves on trade) |
| 069 | Bellsprout | 3 | Wild (GS Rt. 31) |
| 070 | Weepinbell | 12 | Wild (GS Rt. 24, morning/day) |
| 071 | Victreebel | 12 | Leaf Stone on Lv. 12 Weepinbell |
| 072 | Tentacool | 5 | Gen II Egg |
| 073 | Tentacruel | 20 | Wild (Y Rt. 20 Super Rod; GSC Rt. 27 Surf) |
| 074 | Geodude | 2 | Wild (GSC Rt. 46, Dark Cave) |
| 075 | Graveler | 23 | Wild (GSC Rt. 45) |
| 076 | Golem | 23 (15 JP B) | Trade Lv. 23 Graveler; JP B Cinnabar Lab trade for Lv. 15 Kadabra |
| 077 | Ponyta | 5 | Gen II Egg |
| 078 | Rapidash | 14 | In-game trade (GS Pewter City for Lv. 14 C Gloom) |
| 079 | Slowpoke | 5 | Gen II Egg |
| 080 | Slowbro | 15 | Wild (Y Rt. 12 via Surf) |
| 081 | Magnemite | 5 | Gen II Egg |
| 082 | Magneton | 5 | In-game trade (C Power Plant for Lv. 5 Y Dugtrio) |
| 083 | Farfetch'd | 2 | In-game trade (RB Vermilion City for Lv. 2 Spearow from Y/GSC) |
| 084 | Doduo | 4 | Wild (GSC Rt. 22) |
| 085 | Dodrio | 10 | In-game trade (C Blackthorn City for female Lv. 10 Dragonair) |
| 086 | Seel | 5 | Gen II Egg |
| 087 | Dewgong | 5 | In-game trade (Y Cinnabar Lab for Lv. 5 hatched Growlithe) |
| 088 | Grimer | 5 | Gen II Egg |
| 089 | Muk | 5 | In-game trade (Y Cinnabar Lab for Lv. 5 hatched Kangaskhan) |
| 090 | Shellder | 5 | Gen II Egg |
| 091 | Cloyster | 5 | Water Stone on Lv. 5 Shellder |
| 092 | Gastly | 3 | Wild (GSC Sprout Tower 3F, night) |
| 093 | Haunter | 15 | Wild (C Rock Tunnel B1F, night) |
| 094 | Gengar | 15 (14 JP B) | Trade Lv. 15 Haunter; JP B Cerulean City trade for Lv. 14 Machoke |
| 095 | Onix | 3 | In-game trade (GSC Violet City for Lv. 3 Bellsprout) |
| 096 | Drowzee | 5 | Gen II Egg |
| 097 | Hypno | 16 | Wild (GSC Rt. 11) |
| 098 | Krabby | 5 | Gen II Egg |
| 099 | Kingler | 15 | Wild (Y Rt. 25 via Super Rod) |
| 100 | Voltorb | 5 | Gen II Egg |
| 101 | Electrode | 3 | In-game trade (RB Cinnabar Lab for Lv. 3 Raichu) |
| 102 | Exeggcute | 5 | Gen II Egg |
| 103 | Exeggutor | 5 | Leaf Stone on Lv. 5 Exeggcute |
| 104 | Cubone | 5 | Gen II Egg |
| 105 | Marowak | 12 | Wild (C Rock Tunnel 1F, morning/day) |
| 106 | Hitmonlee | 20 | Evolve Tyrogue |
| 107 | Hitmonchan | 20 | Evolve Tyrogue |
| 108 | Lickitung | 5 | Gen II Egg |
| 109 | Koffing | 5 | Gen II Egg |
| 110 | Weezing | 16 | Wild (C Burned Tower B1F) |
| 111 | Rhyhorn | 5 | Gen II Egg |
| 112 | Rhydon | 10 | In-game trade (Y Cinnabar Lab for Lv. 10 Golduck, or GS Blackthorn for female Lv. 10 Dragonair) |
| 113 | Chansey | 5 | Gen II Egg |
| 114 | Tangela | 5 | Gen II Egg |
| 115 | Kangaskhan | 5 | Gen II Egg |
| 116 | Horsea | 5 | Gen II Egg |
| 117 | Seadra | 20 | Wild (Y Rt. 13 Super Rod; GSC Whirl Islands B2F Surf) |
| 118 | Goldeen | 5 | Gen II Egg |
| 119 | Seaking | 10 | Wild (GSC Rts. 4, 24, 25, Cerulean Gym via Surf) |
| 120 | Staryu | 5 | Gen II Egg |
| 121 | Starmie | 5 | Water Stone on Lv. 5 Staryu |
| 122 | Mr. Mime | 5 (3 JP B) | Gen II Egg; JP B Rt. 2 trade for Lv. 3 Jigglypuff |
| 123 | Scyther | 5 | Gen II Egg |
| 124 | Jynx | 10 | In-game trade (RB Cerulean City for Lv. 10 GSC Poliwhirl) |
| 125 | Electabuzz | 15 | Wild (GS Rt. 10) |
| 126 | Magmar | 14 | Wild (GS Burned Tower B1F, morning/night) |
| 127 | Pinsir | 5 | Gen II Egg |
| 128 | Tauros | 5 | Gen II Egg |
| 129 | Magikarp | 5 | Gen II Egg or RBY Rt. 4 Salesman |
| 130 | Gyarados | 15 | Wild (Y Fuchsia City Super Rod; GSC Lake of Rage Surf) |
| 131 | Lapras | 5 | Gen II Egg |
| 132 | Ditto | 10 | Wild (GSC Rts. 34, 35; cannot breed) |
| 133 | Eevee | 5 | Gen II Egg |
| 134 | Vaporeon | 5 | Water Stone on Lv. 5 Eevee |
| 135 | Jolteon | 5 | Thunder Stone on Lv. 5 Eevee |
| 136 | Flareon | 5 | Fire Stone on Lv. 5 Eevee |
| 137 | Porygon | 5 | Gen II Egg |
| 138 | Omanyte | 5 | Gen II Egg |
| 139 | Omastar | 40 | Evolve Omanyte |
| 140 | Kabuto | 5 | Gen II Egg |
| 141 | Kabutops | 40 | Evolve Kabuto |
| 142 | Aerodactyl | 5 | Gen II Egg |
| 143 | Snorlax | 5 | Gen II Egg |
| 144 | Articuno | 50 | Wild (RBY Seafoam Islands) |
| 145 | Zapdos | 50 | Wild (RBY Power Plant) |
| 146 | Moltres | 50 | Wild (RBY Victory Road) |
| 147 | Dratini | 5 | Gen II Egg |
| 148 | Dragonair | 10 | Wild (GSC Rt. 45 via Super Rod) |
| 149 | Dragonite | 55 | Evolve Dragonair |
| 150 | Mewtwo | 70 | Wild (RBY Cerulean Cave) |
| 151 | Mew | 5* | Gen I distribution events only (unobtainable in normal gameplay) |
| 152 | Chikorita | 5 | Starter (GSC) or Gen II Egg |
| 153 | Bayleef | 16 | Evolve Chikorita |
| 154 | Meganium | 32 | Evolve Bayleef |
| 155 | Cyndaquil | 5 | Starter (GSC) or Gen II Egg |
| 156 | Quilava | 14 | Evolve Cyndaquil |
| 157 | Typhlosion | 36 | Evolve Quilava |
| 158 | Totodile | 5 | Starter (GSC) or Gen II Egg |
| 159 | Croconaw | 18 | Evolve Totodile |
| 160 | Feraligatr | 30 | Evolve Croconaw |
| 161 | Sentret | 2 | Wild (GSC Rts. 1, 29) |
| 162 | Furret | 6 | Wild (GSC Rt. 1, morning/day) |
| 163 | Hoothoot | 2 | Wild (GSC Rts. 1, 2, 29, 30, 31) |
| 164 | Noctowl | 4 | Wild (C Rt. 2, night) |
| 165 | Ledyba | 3 | Wild (SC Rts. 2, 30, 31, 36) |
| 166 | Ledian | 7 | Wild (SC Rt. 2, morning) |
| 167 | Spinarak | 3 | Wild (GC Rts. 2, 30, 31, 36) |
| 168 | Ariados | 7 | Wild (GC Rt. 2, night) |
| 169 | Crobat | 14 | Friendship level-up from Lv. 13 C Golbat |
| 170 | Chinchou | 5 | Gen II Egg |
| 171 | Lanturn | 27 | Evolve Chinchou |
| 172 | Pichu | 5 | Gen II Egg |
| 173 | Cleffa | 5 | Gen II Egg |
| 174 | Igglybuff | 5 | Gen II Egg |
| 175 | Togepi | 5 | Gen II Egg / Mystery Egg |
| 176 | Togetic | 6 | Friendship level-up from Lv. 5 Togepi |
| 177 | Natu | 5 | Gen II Egg |
| 178 | Xatu | 15 | In-game trade (C Pewter City for Lv. 15 C Haunter) |
| 179 | Mareep | 5 | Gen II Egg |
| 180 | Flaaffy | 15 | Evolve Mareep |
| 181 | Ampharos | 30 | Evolve Flaaffy |
| 182 | Bellossom | 14 | Sun Stone on Lv. 14 C Gloom |
| 183 | Marill | 5 | Gen II Egg |
| 184 | Azumarill | 18 | Evolve Marill |
| 185 | Sudowoodo | 5 | Gen II Egg |
| 186 | Politoed | 10 | Trade Lv. 10 GSC Poliwhirl holding King's Rock |
| 187 | Hoppip | 3 | Wild (C Rts. 29, 30, 31) |
| 188 | Skiploom | 18 | Evolve Hoppip |
| 189 | Jumpluff | 27 | Evolve Skiploom |
| 190 | Aipom | 5 | Gen II Egg |
| 191 | Sunkern | 5 | Gen II Egg |
| 192 | Sunflora | 5 | Sun Stone on Lv. 5 Sunkern |
| 193 | Yanma | 5 | Gen II Egg |
| 194 | Wooper | 4 | Wild (GSC Rt. 32) |
| 195 | Quagsire | 15 | Wild (GSC Ruins of Alph, Union Cave via Surf) |
| 196 | Espeon | 6 | Daytime friendship level-up from Lv. 5 Eevee |
| 197 | Umbreon | 6 | Nighttime friendship level-up from Lv. 5 Eevee |
| 198 | Murkrow | 5 | Gen II Egg |
| 199 | Slowking | 5 | Trade Lv. 5 Slowpoke holding King's Rock |
| 200 | Misdreavus | 5 | Gen II Egg |
| 201 | Unown | 5 | Wild (GSC Ruins of Alph; cannot breed) |
| 202 | Wobbuffet | 5 | Gen II Egg |
| 203 | Girafarig | 5 | Gen II Egg |
| 204 | Pineco | 5 | Gen II Egg |
| 205 | Forretress | 31 | Evolve Pineco |
| 206 | Dunsparce | 4 | Wild (GSC Dark Cave) |
| 207 | Gligar | 5 | Gen II Egg |
| 208 | Steelix | 3 | Trade Lv. 3 GSC Onix holding Metal Coat |
| 209 | Snubbull | 5 | Gen II Egg |
| 210 | Granbull | 15 | Wild (C Rt. 6, morning/day) |
| 211 | Qwilfish | 5 | Gen II Egg |
| 212 | Scizor | 5 | Trade Lv. 5 Scyther holding Metal Coat |
| 213 | Shuckle | 5 | Gen II Egg |
| 214 | Heracross | 5 | Gen II Egg |
| 215 | Sneasel | 5 | Gen II Egg |
| 216 | Teddiursa | 2 | Wild (C Dark Cave) |
| 217 | Ursaring | 25 | Wild (C Dark Cave, Rt. 45 side, morning/day) |
| 218 | Slugma | 5 | Gen II Egg |
| 219 | Magcargo | 38 | Evolve Slugma |
| 220 | Swinub | 5 | Gen II Egg |
| 221 | Piloswine | 33 | Evolve Swinub |
| 222 | Corsola | 5 | Gen II Egg |
| 223 | Remoraid | 5 | Gen II Egg |
| 224 | Octillery | 25 | Evolve Remoraid |
| 225 | Delibird | 5 | Gen II Egg |
| 226 | Mantine | 5 | Gen II Egg |
| 227 | Skarmory | 5 | Gen II Egg |
| 228 | Houndour | 5 | Gen II Egg |
| 229 | Houndoom | 24 | Evolve Houndour |
| 230 | Kingdra | 20 | Trade Lv. 20 Seadra holding Dragon Scale |
| 231 | Phanpy | 2 | Wild (C Rt. 46) |
| 232 | Donphan | 25 | Evolve Phanpy |
| 233 | Porygon2 | 5 | Trade Lv. 5 Porygon holding Up-Grade |
| 234 | Stantler | 5 | Gen II Egg |
| 235 | Smeargle | 5 | Gen II Egg |
| 236 | Tyrogue | 5 | Gen II Egg |
| 237 | Hitmontop | 20 | Evolve Tyrogue |
| 238 | Smoochum | 5 | Gen II Egg |
| 239 | Elekid | 5 | Gen II Egg |
| 240 | Magby | 5 | Gen II Egg |
| 241 | Miltank | 5 | Gen II Egg |
| 242 | Blissey | 6 | Friendship level-up from Lv. 5 Chansey |
| 243 | Raikou | 40 | Wild (GSC roaming Johto) |
| 244 | Entei | 40 | Wild (GSC roaming Johto) |
| 245 | Suicune | 40 | Wild (GS roaming Johto; C Tin Tower) |
| 246 | Larvitar | 5 | Gen II Egg |
| 247 | Pupitar | 20 | Wild (C Mt. Silver Cave summit, morning/day) |
| 248 | Tyranitar | 55 | Evolve Pupitar |
| 249 | Lugia | 40 | Wild (S Whirl Islands) |
| 250 | Ho-Oh | 40 | Wild (G Tin Tower) |
| 251 | Celebi | 30* | Event (C Ilex Forest GS Ball, built into 3DS Virtual Console; 5* via Gen II distribution events) |

## Sources

- [Bulbapedia — Underleveled Pokémon](https://bulbapedia.bulbagarden.net/wiki/Underleveled_Pok%C3%A9mon)
- [Bulbapedia — In-game trade](https://bulbapedia.bulbagarden.net/wiki/In-game_trade)
