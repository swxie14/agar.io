### Overall notes
All code that creates new bodies should look somewhat similar, and all code that destroys bodies should look somewhat similar. I guess we could have one collision detection function which then in turn calls the appropriate collision handler based on the types of the two bodies involved (eg planet with pellet is eat, planet with planet is devour/recombine)

The only collisions that matter are those of planets with other bodies (i.e. we don't care about the collision of a pellet with a pellet, or a virus with a pellet etc). Therefore, the collision function can detect collisions by looping through just planets.

### Creates new bodies
- pellet generation 
- Split ability 
- Eject ability 
- Viruses (creates and destroys bodies)

### Destroys bodies
- Eat ability
- Devour ability
- Recombine ability 
    - Implemet this as some sort of recombination countdown. Initially, just after splitting, the planets of a player strongly repel each other. Over time, as the timer counts down, the repulsion gets weaker. Eventually, the planets overlap, and the exact same code that handles devouring can be used to handle recombination (one planet of a playe simply devours the other)
- Viruses (creates and destroys bodies)


### smarter collision logic 
- The basics are similar to space invaders (project 4). Every time a body is generated, it needs to in some way be able to detect collisions


### Other
- Player control
    - Create a key register (an array/list of all the keys of interest). The key handler should only be responsible for updating this key register, and any function that involves controls will just read the key register. The keys of interest are defined in sdl_wrapper.h and sdl_wrapper.c
    - Maybe the key register can be a boolean array index by the enums themselves. So checking whether the space bar is pressed would be "if (state->key_register[SPACE_BAR])".
- Points
- adjust planet radius with mass
    - A square root relation? a log relation?
- leaderboard 
    - Text at the top right that does not interact with anything else in the scenepp
- Dumb bots
- Smart bots 
- Multiplayer: 2 players on same keyboard (WASD, arrows) 
- Skins/Themes




