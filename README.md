# hippodrome-utils
Common utilities used for enhancement in team hippodrome port

## The library

A small C11 static library (`hippodrome_utils`, CMake alias `hippodrome::utils`) with the game-independent parts of
the enhancements in [docs/specs](docs/specs). Each port adds this repository as a submodule, calls
`add_subdirectory(hippodrome-utils)` and links `hippodrome::utils`; the port reads its own game's battle state, feeds
it in, and draws the result. Nothing here knows a game's memory layout.

| Header | What it does | Spec |
|---|---|---|
| `hippodrome/stats.h` | Gen 1/2 stat formula, stat stage ratios and paralysis as data (`hu_speed_rules`, `hu_gb_speed_rules`), effective Speed | SPEED_STAT_ESTIMATE |
| `hippodrome/speed_estimate.h` | A Speed range per Pokémon, narrowed from who moved first (`hu_speed_observe`) | SPEED_STAT_ESTIMATE |
| `hippodrome/trainer_memory.h` | The trainer memory store: per game/cup/division/round/trainer, the team, moves seen and Speed ranges; a small versioned file with a CRC (`hu_tm_load`/`hu_tm_save`) | TRAINER_MEMORY |
| `hippodrome/summary_card.h` | The summary bar cards: states, revealed moves, HP bands, how the model should look (`hu_card_model_look`) | PARTY_SUMMARY_BARS |
| `hippodrome/hue_choice.h` | The player's hue per Pokémon: fingerprints (`hu_hue_id_of`), the games' nickname hue (`hu_hue_nickname_shift`), the picker's 15° steps (`hu_hue_step`) the D-pad's 1° steps (`hu_hue_nudge`), the stick's smooth turn (`hu_hue_stick_step`, `hu_hue_turn_in_range`), the picker's range ends (`hu_hue_at_limit`), a small versioned side file with a CRC (`hu_hue_load`/`hu_hue_save`) | HUE_CHANGE |
| `hippodrome/move_description.h` | Which move's description the held D-pad direction shows in the move menu, with its window's animation | MIDBATTLE_MOVE_DESCRIPTION |
| `hippodrome/order_queue.h` | The order queue's display state machine, cancel rules, and entry timing. The port supplies the open and pick frames to `hu_oq_init`; `hu_oq_command_frame` reports when to act. | ORDER_QUEUEING |
| `hippodrome/text_font.h` | Glyphs for translated text in the games' font style (white fill, dark outline from 16 px) as IA8 textures, from GNU Unifont bitmaps or the Pop outline font (small text plain, bold, or edged: `HU_GLYPH_EDGED`), and UTF-8 decoding. The fonts and their licences are in `assets/font` (`HIPPODROME_UTILS_FONT_DIR` in CMake) | TRANSLATION |
| `hippodrome/statexp_difficulty.h` | Stat Exp difficulty: independent Minimum and Maximum per side (`hu_se_bounds`), with Vanilla, quadratic presets (reversed for rentals), or Custom. Validate edits with `hu_se_bounds_fix`, clamp stats with `hu_se_bounds_apply`, and get numeric bounds for Speed estimates with `hu_se_bounds_se_range`. The older `hu_se_setting` API is deprecated. | STATEXP_DIFFICULTY |
| `hippodrome/analog_dpad.h` | The stick as the D-pad: each axis pressed past half tilt with release hysteresis, diagonals included (`hu_analog_dpad_update`); per-axis stick claims and the LZ claim for the screens that read them themselves (`hu_stick_claim`, `hu_lz_claim`, `hu_input_claims_read`) | ANALOG_TO_DIGITAL, LZ_BUTTON |
| `hippodrome/rental_nav.h` | The rental selection screen's extra buttons: a page up / down in the rental grid (`hu_rn_page`), the hovered party slot's steps (`hu_rn_hover_step`), taking a Pokémon out of the party (`hu_rn_remove_slot`) and the alphabetical order of names in any of the ports' languages (`hu_rn_name_compare`, `hu_rn_sort_order`) | BETTER_RENTAL_NAVIGATION |
| `hippodrome/combo_button.h` | The combo button: LZ held in the battle's pick menus makes the face buttons the C buttons (Map; Start / Z are L / R, and B / A on L / R in a switch menu for more than three), or keeps the C buttons for LZ in battle (Guard), per controller read (`hu_combo_update`, the menu context from `hu_combo_set_context`); the menus' button glyphs in the C-button, Nintendo, Xbox or PlayStation style, drawn as RGBA (`hu_combo_glyph_for`, `hu_combo_glyph_render`) | COMBO_BUTTON |
| `hippodrome/level_adjustment.h` | Levelling a picked Pokémon up or down to a cup's level range: the minimum obtainable level of #001-#251 (`hu_la_min_obtainable_level`), the lowest level a species can legally know a move at over Red/Blue, Yellow, Gold/Silver and Crystal with trade-backs and Gen II breeding (`hu_la_move_legal_level`, `hu_la_move_min_level`; tables written by `tools/level_adjustment/gen_learnsets.py` from pret's disassemblies) and the result for one Pokémon (`hu_la_adjust`: up, down, or refused with the moves that refuse it) | LEVEL_ADJUSTMENT, TRADEBACK_MOVES_LEGAL |
| `hippodrome/pokemon_ids.h` | Gen I / II species (`hu_species`, national dex) and move ids (`hu_move`) as enums named after pret's disassemblies (`HU_SPECIES_PIKACHU`, `HU_MOVE_THUNDERBOLT`); generated with the level adjustment tables | LEVEL_ADJUSTMENT |
| `hippodrome/window_anim.h` | The timing of a window that expands, then fills (and empties, then contracts): design principle 2 | AGENTS.md |

Formulas come from the decompilations (pokestadium0's `Battle_ComputePokemonStat`, the stage table at `D_8218ADF4`,
`Battle_ApplyParalysisSpeedCut`) and match pokered's. Rules that differ between games or mods (the stage table, the
paralysis cut, the stat cap) are data in `hu_speed_rules`, and move ids are 16-bit, so custom moves from mods fit.

Rules that only one game has stay in that game's port (for example Stadium Zero showing a Poké Ball Cup trainer's
team in the other cups).

### Building and testing

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The tests build only when this is the top-level project (`HIPPODROME_UTILS_TESTS`).
