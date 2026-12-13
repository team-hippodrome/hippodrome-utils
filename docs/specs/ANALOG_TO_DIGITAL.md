# What it is
Most of Pokemon Stadium's functionality doesn't use the analog stick so it can serve as a mirror of D-pad movements in the vast majority of cases. This enhancements adds that bypass

The exceptions are:
- On the rental confirmation screen, where per [hue change](docs\specs\HUE_CHANGE.md) the analog stick and d-pad both control the use 
- Ekans' Hoop Hurl Minigame in stadium 1
- Stadium 1's Gallery mode
- Stadium 2, wherever the game reads the stick itself (it then keeps its analog value; most of these also read the D-pad, which wins when held or is added on top):
  - Tumbling Togepi, Delibird's Gift and Gutsy Golbat (the D-pad is full speed, the stick analog)
  - Barrier Ball (Mr. Mime) (stick plus 0.75 times the D-pad; the game already mirrors the stick onto the D-pad there itself, which stays as it is)
  - walking around Mini-Game Park
  - My Room's free cursor (the D-pad is full speed, the stick analog)
  - the Pokémon Quiz modes that map the stick onto the D-pad themselves
  - the cameras the stick turns: the battle's input camera, the fragment57 scene camera, the mini-game debug camera, the controller-3 grid picker and the debug model viewer

In all other instances, analog stick and d-pad inputs should be treated as equivalent.