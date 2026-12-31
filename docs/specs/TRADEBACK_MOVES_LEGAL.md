# What it is
Stadium (Zero) and Stadium 1 check each Pokémon's moveset in battle and flag a move the Gen I games can't teach at
that level (Zero tints the trainer's name). Moves obtained through the Time Capsule from Gold, Silver and Crystal are
legitimate but get flagged: a Gen I move learnt at a lower level in Gen II, a Gen II TM, a Crystal move tutor move,
a Gen II egg move, or a level-up move a Gen II egg hatched with because both parents knew it. This enhancement makes
the game's own legality check accept them, like PCNY_MOVES_LEGAL does for Stadium 2's event moves.

The rule is the one LEVEL_ADJUSTMENT uses to decide whether a Pokémon can be levelled down
(`hu_la_move_legal_level` in `hippodrome/level_adjustment.h`). It only ever clears the game's flag: moves the game
already accepts (its own event exceptions included) stay legal.
