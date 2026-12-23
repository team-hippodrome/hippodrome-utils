# What it is

In Stadium 1 and 2, the Gym Leader Castle (GLC) does not have the Continue function that Stadium Cups have: winning with no faints does not award a continue. This enhancement adds that feature to the Gym Leader Castle in two formats called "On" and "Cup." The Launcher lists them as "Off," "On," and "Cup."

The description of the options should say:
> Rewards continues for clearing GLC fights without a single Pokemon fainting. "On" keeps the current format, while "Cup" redesigns the GLC to behave like the Stadium Cups, where players fight trainers in sets of 8 in a row. Additional trainers are added to ensure that each cup in the GLC has 8 trainers.

This enhancement is set to "On" by default.

## On
On simply adds continues to the Gym Leader Castle without changing the format beyond that.

## Cup
Cup reformats the Gym Leader Castle to behave like Stadium Cups, in which you fight 8 opponents per cup.

Since the Elite 4 causes the number of trainers in the GLC not to be cleanly divisible by 8, Cup adds additional trainers to round out the roster. Their Stat Exp. and DVs should be comparable to those of the Elite 4 and Champion.

When Cup is enabled, the node-based GLC map "combines" nodes according to the Gym Leaders they contain. The first node in Stadium 1 makes the Pewter and Cerulean Gym nodes appear "hovered," while the first node in Stadium 2 makes Violet, Azalea, and Goldenrod appear hovered. Hovering over a node shows all Gym Leaders contained in that node's cup.

Trainers fight in the same arenas as they do in the vanilla game, so the arena can change between fights in the same cup.

## Stadium 1 GLC Cups
GLC cups in Stadium 1 append the gym roster of even-numbered gyms to the rosters of odd-numbered gyms. For example, the trainers in the first GLC cup would be the trainers from Pewter and Cerulean:

1. Bug Boy
2. Lad
3. Jr♂
4. Brock
5. Fisher
6. Jr♀
7. Swimmer
8. Misty

### Stadium 1 Elite 4

Since the Elite 4 contains only 5 trainers, different versions of the Rival and a battle with Professor Oak are included, making the Elite 4 cup:

1. Lorelei
2. Bruno
3. Agatha
4. Lance
5. Rival
6. Blue
7. Gary
8. Oak

#### Rival/Blue/Gary

Rival, Blue, and Gary all share the same graphics and should follow their canonical names in other languages. Blue is the game character, Gary is the anime character, and Rival is simply the generic term "rival."

Rival will always have the rival's rental team (the one with the Clefable).

Blue will have the Rival's RGB team depending on the party's starter choice (see `docs\specs\game_specific\1\RIVAL_BUG_FIX.md` for details). Gary will have the Rival's Yellow team. The correspondence between the two is shown below.

For Round 1:

| RGB Starter Choice | Yellow Fight History                 | Blue Team                   | Gary Team                    | Shared                                          |
| ------------------ | ------------------------------------ | --------------------------- | ---------------------------- | ----------------------------------------------- |
| Charmander         | Lose at Oak’s Lab & lose on Route 22 | Blastoise, Dodrio           | Vaporeon, Sandslash          | Magneton, Alakazam, Arcanine, Exeggutor  |
| Squirtle           | Win at Oak’s Lab & win on Route 22   | Venusaur, Gyarados, Dodrio  | Jolteon, Cloyster, Sandslash | Arcanine, Alakazam, Exeggutor            |
| Bulbasaur          | Win at Oak’s Lab & skip Route 22     | Charizard, Gyarados, Dodrio | Flareon, Cloyster, Sandslash | Alakazam, Magneton, Exeggutor            |

Round 2:

| RGB Starter Choice | Yellow Fight History                 | Blue Team                            | Gary Team                               | Shared                                                     |
| ------------------ | ------------------------------------ | ------------------------------------ | --------------------------------------- | ---------------------------------------------------------- |
| Charmander         | Lose at Oak’s Lab & lose on Route 22 | Blastoise                            | Vaporeon                                | Magneton, Alakazam, Arcanine, Exeggutor, Sandslash  |
| Squirtle           | Win at Oak’s Lab & win on Route 22   | Venusaur, Gyarados, Magneton, Dodrio | Jolteon, Cloyster, Exeggutor, Sandslash | Arcanine, Alakazam                                  |
| Bulbasaur          | Win at Oak’s Lab & skip Route 22     | Charizard, Gyarados, Dodrio          | Flareon, Cloyster, Sandslash            | Alakazam, Magneton, Exeggutor                       |

When using a rental team, Blue/Gary will use the Venusaur/Jolteon team.

#### Oak

Oak's trainer portrait is created from his Pokemon Lab graphics, with his face and eyes combined into one sprite.

Oak's Round 1 team is based on his unused RGB fight and the Pokemon he uses in the anime.

```
Oak Round 1

Exeggutor
- Explosion
- Sleep Powder
- Psychic
- Mega Drain

Gyarados
- Hydro Pump
- Thunderbolt
- Body Slam
- Hyper Beam

Arcanine
- Flamethrower
- Body Slam
- Fire Blast
- Toxic

Tauros
- Hyper Beam
- Blizzard
- Body Slam
- Earthquake

Charizard
- Earthquake
- Swords Dance
- Body Slam
- Flamethrower

Dragonite
- Wrap
- Thunder Wave
- Ice Beam
- Thunderbolt
```

In Round 2, Oak uses a "Big 6" Generation 1 OU team.

```
Oak Round 2 Team

Alakazam
- Psychic
- Seismic Toss
- Thunder Wave
- Recover

Exeggutor
- Psychic
- Sleep Powder
- Mega Drain
- Explosion

Starmie
- Psychic
- Blizzard
- Thunder Wave
- Recover

Chansey
- Ice Beam
- Thunderbolt
- Thunder Wave
- Soft-Boiled

Snorlax
- Body Slam
- Self-Destruct
- Reflect
- Rest

Tauros
- Body Slam
- Earthquake
- Blizzard
- Hyper Beam
```

Oak's Pokemon have maximum DVs and Stat Exp.

## Stadium 2 GLC Cups

Due to variable Gym lengths and a wider gap in difficulty between Gym Leaders and their Gym Trainers, Stadium 2's GLC Cups are more explicitly designed. Two trainers are added: Cal, using his Free Battle portraits, and Earl, using his Academy graphics to create a portrait. Cal's and Earl's teams are listed in the sections following the cup listings.

### Stadium 2 GLC Cup Listings

#### 1st Cup
Combines Violet, Azalea, and Goldenrod.

Trainer order:
1. Bird Keeper Matt (Violet)
2. Bug Catcher Chaz (Azalea)
3. Twins Min & Lyn (Azalea)
4. Lass Lois (Goldenrod)
5. Beauty Rita (Goldenrod)
6. Falkner (Violet)
7. Bugsy (Azalea)
8. Whitney (Goldenrod)

#### 2nd Cup
Combines Ecruteak, Cianwood, Olivine, and the first two Blackthorn trainers.

The first two Blackthorn trainers appear this early because they are not really trying to be Dragon-type trainers, and moving them prevents the Team Rocket fight from being split up.

1. Medium Holly (Ecruteak)
2. Sage Ty (Ecruteak)
3. Blackbelt Nick (Cianwood)
4. Cooltrainer M Vince (Blackthorn)
5. Cooltrainer F Gloria (Blackthorn)
6. Morty (Ecruteak)
7. Chuck (Cianwood)
8. Jasmine (Olivine)

#### 3rd Cup
Plays the Rocket takeover cutscene upon being unlocked. Covers the takeover, Mahogany, and Clair.

1. Rocket Grunt M (Takeover)
2. Rocket Grunt F (Takeover)
3. Rocket Executive F (Takeover)
4. Rocket Executive M (Takeover)
5. Boarder Alvin (Mahogany)
6. Skier Kathy (Mahogany)
7. Pryce (Mahogany)
8. Clair (Blackthorn)

Plays the Johto GLC clear cutscene upon being beaten. It does not unlock the Elite 4 at the top of the Johto GLC.

Plays the Kanto GLC unlock cutscene upon being beaten.

#### 4th Cup

Covers the Kanto Gym Leaders, who use their own graphics. Trainers are fought in their respective arenas.


1. Brock
2. Misty
3. Lt. Surge
4. Erika
5. Sabrina
6. Janine
7. Blaine
8. Blue

Also Plays the Kanto Gym Leader Castle clear cutscene upon being beaten, but does not register the GLC as complete.

#### Kanto Cup Difficulty

In Round 2, the Kanto Gym Leaders carry more Stat Exp. than the Elite 4 (48640-53760 against 38400-46080), and the player's rentals never improve (the castle uses the Poke Cup rental table in both rounds). That makes the 4th Cup harder than the 5th Cup's Elite 4 and Lance, even though the Kanto Gym Leaders come earlier.

When "Cup" is selected, the Launcher shows a second option under it, "Kanto Cup difficulty," with the choices "Raw" and "Balanced." It is set to "Balanced" by default: these fights were never meant to be played back to back.

The description of the option should say:
> "Raw" keeps the Kanto Gym Leaders' teams as they are. "Balanced" makes the Kanto Gym Leaders use Pokemon of their own type and gives them Stat Exp. and DVs at Elite 4 levels, so the 4th Cup is no harder than the 5th.

Balanced changes only the 4th Cup:
- In Round 1, every Kanto Gym Leader except Blue uses only Pokemon that share their speciality type. Pokemon that already share it keep their movesets, items and slots. Each one that does not is replaced by a Pokemon from that leader's anime, manga or game appearances that shares the type. The newcomer takes the slot, keeps the replaced Pokemon's held item when that still obeys the item clause, and gets a moveset that the game's legality check accepts.
- In Round 2, every Kanto Gym Leader except Blue uses their Raw Round 1 team. Each leader keeps their own Round 2 COM AI profile.
- Blue has new teams detailed below based on repeating the types of the other Kanto leaders. In Round 2 he also represents the types of the first 5 Johto leaders.
- In both rounds, the Stat Exp. and DVs of all eight leaders, Blue included, are at Elite 4 levels, using Lance's values. In Round 1 that is 30720 Stat Exp. (33280 for the first Pokemon) and DVs Def 5, Spe 4, Spc 5. In Round 2 it is 46080 Stat Exp. and DVs Def 10, Spe 9, Spc 10. Each Pokemon keeps its own Attack DV, which sets its gender and its Hidden Power.
- Red is unchanged, including his Stat Exp. and DVs.

Replacements (Round 1 only; Round 2 uses the Raw Round 1 teams):

|Leader|Replaced|Newcomer|Appearance|
|---|---|---|---|
|Lt. Surge|Porygon|Pikachu|Red/Blue (Surge's Pikachu)|
|Sabrina|Wigglytuff|Kadabra|Red/Blue, anime|
|Sabrina|Furret|Espeon|Gold/Silver|
|Misty|Togetic|Lapras|Gold/Silver|
|Misty|Sunflora|Seaking|anime (Goldeen)|
|Erika|Chansey|Vileplume|Red/Blue|
|Erika|Vaporeon|Victreebel|Red/Blue, Gold/Silver|
|Janine|Stantler|Venomoth|Gold/Silver|
|Janine|Gligar|Muk|Koga's in Red/Blue; Janine's Round 2 team in Stadium 2|
|Brock|Pinsir|Rhydon|Gold/Silver (Rhyhorn); Brock's Round 2 team in Stadium 2|
|Brock|Forretress|Sudowoodo|anime (Diamond and Pearl)|
|Blaine|Parasect|Magmar|Gold/Silver, anime|
|Blaine|Octillery|Arcanine|Red/Blue|
|Blue|Pidgeot|Venusaur|Possible Starter pick, Pidgeot moved to Round 2 team|
|Blue|Exeggutor|Jolteon|Possible evolution in Yellow, Exeggutor moved to Round 2 team|

```
Pikachu @ Light Ball
- Thunderbolt
- Quick Attack
- Agility
- Thunder Wave

Kadabra @ Quick Claw
- Psychic
- ThunderPunch
- Recover
- Reflect

Espeon @ Miracleberry
- Psychic
- Bite
- Swift
- Quick Attack

Lapras @ PRZCureBerry
- Surf
- Ice Beam
- Body Slam
- Rain Dance

Seaking @ Scope Lens
- Waterfall
- Horn Attack
- Agility
- Rain Dance

Victreebel @ Scope Lens
- Razor Leaf
- Sleep Powder
- Sludge Bomb
- Swords Dance

Vileplume @ Bitter Berry
- Petal Dance
- Acid
- Stun Spore
- Moonlight

Venomoth @ Scope Lens
- Psybeam
- Supersonic
- Toxic
- Sludge Bomb

Muk @ PRZCureBerry
- Sludge Bomb
- Attract
- Toxic
- Fire Punch

Rhydon @ Focus Band
- Rock Slide
- Stomp
- Horn Attack
- Earthquake

Sudowoodo @ Mint Berry
- Rock Throw
- Low Kick
- Mimic
- Selfdestruct

Magmar @ Quick Claw
- Fire Punch
- ThunderPunch
- Confuse Ray
- Sunny Day

Arcanine @ Focus Band
- Flame Wheel
- Bite
- Agility
- Sunny Day

Venusaur @ Quick Claw  
- Giga Drain  
- Light Screen  
- Toxic  
- Leech Seed  

Jolteon @ PRZ Cure Berry  
- Roar  
- Mimic  
- Shadow Ball  
- Thunderbolt 
```

Item clause: 
- Erika's Vileplume cannot keep Chansey's Lucky Punch, so it holds a Bitter Berry to match its pedal dance set.
- Lt. Surge's Pikachu holds a Light Ball instead of Porygon's PRZCureBerry.
- Every other newcomer keeps the replaced Pokemon's item. No team holds an item twice.

##### Blue Round 2 Team
```
Exeggutor @ Quick Claw  
- Giga Drain  
- Sludge Bomb  
- Sleep Powder  
- Psychic  

Lanturn @ Miracle Berry  
- Thunderbolt  
- Thunder Wave  
- Ice Beam  
- Surf  

Magcargo @ Leftovers  
- Flamethrower  
- Rock Slide  
- Earthquake  
- Toxic  

Pidgeot @ PRZ Cure Berry  
DVs: 7 HP / 12 Atk / 13 Def  
- Whirlwind  
- Steel Wing  
- Hidden Power [Flying]  
- Mirror Move  

Heracross @ Focus Band  
- Reversal  
- Megahorn  
- Earthquake  
- Counter  

Gengar @ King's Rock  
- Psychic  
- Ice Punch  
- Fire Punch  
- Thunderbolt  
```


#### 5th Cup

Plays the Elite 4 intro cutscene upon being unlocked.

Trainers have the arena in which they are fought listed next to them. The battle theme is set to the arena's usual theme.

1. Cal (Free Battle)
2. Will (Elite 4 #1)
3. Koga (Elite 4 #2)
4. Bruno (Elite 4 #3)
5. Karen (Elite 4 #4)
6. Lance (Champion)
7. Red (Mt. Silver)
8. Earl (Academy)

### Cal's Team

Cal's teams are based on Pokemon that can be rolled in Battle Now!, prioritizing Johto Pokemon.

Round 1:
```
Mareep♀ @ PRZCureBerry
- Thunder
- Iron Tail
- Swift
- Flash

Cyndaquil♀ @ Mint Berry
- Flame Wheel
- Cut
- Rollout
- SmokeScreen

Chikorita♀ @ Ice Berry
- Giga Drain
- Tackle
- Mud-Slap
- Reflect

Larvitar♀ @ Berry Juice
- Earthquake
- Bite
- Sandstorm
- Leer

Teddiursa♀ @ Bitter Berry
- Slash
- Rollout
- Defense Curl
- Leer

Remoraid♀ @ Burnt Berry
- BubbleBeam
- Psybeam
- Thief
- Defense Curl
```

Round 2:
```
Ampharos♀ @ Magnet
- Thunder
- Iron Tail
- Cotton Spore
- Rain Dance

Donphan♀ @ Soft Sand
- Earthquake
- Rapid Spin
- Flail
- Curse

Miltank♀ @ Pink Bow
- Stomp
- Fire Punch
- Rollout
- Defense Curl

Skarmory♀ @ Metal Coat
- Steel Wing
- Fly
- Swift
- Sand-Attack

Houndoom♀ @ BlackGlasses
- Flamethrower
- Bite
- Smog
- Roar

Octillery♀ @ Mystic Water
- Octazooka
- Aurora Beam
- Psybeam
- Hyper Beam
```

### Earl's Team
Earl's Pokemon are based on competitive Generation 2 OU teams, adjusted for Item Clause.

Round 1:
```
Smeargle @ Quick Claw
- Spore
- Agility
- Baton Pass
- Spikes

Scizor @ PRZ Cure Berry
IVs: 26 Atk / 26 Def
- Hidden Power [Bug]
- Agility
- Baton Pass
- Swords Dance

Snorlax @ Leftovers
- Double-Edge
- Earthquake
- Belly Drum
- Protect

Marowak @ Thick Club
IVs: 26 Atk / 26 Def
- Earthquake
- Rock Slide
- Fire Blast
- Hidden Power [Bug]

Jolteon @ Gold Berry
IVs: 14 HP / 28 Atk / 26 Def
- Agility
- Thunder
- Hidden Power [Water]
- Baton Pass

Machamp @ Miracle Berry
IVs: 26 Atk / 26 Def
- Cross Chop
- Rock Slide
- Meditate
- Hidden Power [Bug]
```

Round 2:
```
Zapdos @ King's Rock
IVs: 22 Atk / 26 Def
- Thunder
- Hidden Power [Ice]
- Sleep Talk
- Rest

Snorlax @ Leftovers
- Double-Edge
- Earthquake
- Curse
- Rest

Cloyster @ Miracle Berry
- Surf
- Ice Beam
- Toxic
- Explosion

Exeggutor @ Bright Powder
- Sleep Powder
- Psychic
- Giga Drain
- Explosion

Steelix @ Gold Berry
- Earthquake
- Curse
- Roar
- Explosion

Vaporeon @ Mystic Water
- Surf
- Growth
- Sleep Talk
- Rest
```

Earl's Round 1 DVs are set at Atk 11, Def 10, Spe 10, Spc 11, adjusted for Hidden power type.  Earl's Round 2 DVs are maxed out

### Earl Dialogue Lines

|Line|Trigger|Notes|
|---|---|---|
|"Hoo, ho! Not so fast! You still have one final test before you clear the CASTLE!"|Intro Line||
|"If you made it this far, we must battle! For research!"|Alternative Intro Line|
|"Too cool for school? Let's see just how far street smarts will get you!"|First Pokemon sent out, save file never completes trainer class in the academy|
|"Let's see if you're the type of dropout that joins SILPH CO. or the type that becomes a BIKER!"|First Pokemon sent out, save file has trainer class completed but doesn't have Elite Four class completed in the academy|
|"This should be easy for a star student like you, right?"|First Pokemon sent out, save file has Elite Four class completed in the academy|
|"No, no, this won't do! Come back, {}!"|Voluntary Switch|
|"{} is ideal for this situation."|Send out after Voluntary Switch|
|"A critical hit like that hardly matters in the grand scheme of things!"|Landing Critical Hit|Joke on "Crit didn't matter" in competitive Pokemon Slang|
|"Hmph... you weren't gambling on landing that critical hit, right?"|Receiving Critical Hit|Joke on "Crit didn't matter" in competitive Pokemon Slang|
|"Glad you remembered that lesson, unlike SOME students."|Own pokemon being statused by a move that shares the type of the Pokemon (e.g. Snorlax Paralyzed by Body Slam)|Reference to the fact that at one point Earl's Pokemon Academy had better documentation than Smogon on gen1 mechanics. For years the gen1 battle simulators let normal types be paralyzed by Body Slam but Earl mentioned that this wasn't the case in gen1 in one of his lessons.|
|"Pay attention, student! This is called gaining a tempo."|Using Explosion||
|"....and that is called losing a tempo."|Landing Explosion on a Rock, Ghost, or Steel Type Pokemon|
|"The school board can't stop me from doing this!"|Using Baton Pass|Reference to Smogon's Baton Pass restrictions|
|"If you need a refresher on the type chart, you can always come back to the ACADEMY!"|Hit by a move that his Pokemon is immune to|
|"You might want to brush up on battling theory at the ACADEMY before trying again."|Win Quote|
|"See me after class!"|Alternative Win Quote|
|"Tsk tsk... that was a sloppy performance."|Alternative Win Quote|
|"Congratulations! You earned this!"|Lose Quote|
|"You passed with flying colors!"|Alterative Lose Quote|
|"Perhaps you should be teaching the class instead!"|Alterative Lose Quote|
|"You're quitting after you've come this far? That's unfortunate."|Forfeit Reaction|
|"There is no such thing as bad luck, just poor planning."|Alternative Forfeit Reaction|
|"It's easy to play to lose, easier to play to win. But playing to draw requires true skill!"|Draw Reaction|
|"A minor setback..."|Fainted Pokemon Reaction|
