### Overall notes
All code that creates new bodies should look somewhat similar, and all code that destroys bodies should look somewhat similar. I guess we could have one collision detection function which then in turn calls the appropriate collision handler based on the types of the two bodies involved (eg planet with pellet is eat, planet with planet is devour/recombine)

The only collisions that matter are those of planets with other bodies (i.e. we don't care about the collision of a pellet with a pellet, or a virus with a pellet etc). Therefore, the collision function can detect collisions by looping through just planets. Maybe call the overall "circle overlapping circle" collision detection function something like "cover_detection". In other words, eat, devour, and recombine are all subsets of cover.

### Creates new bodies
- pellet generation (triggered by time)
- Split ability (triggered by key / virus)
    - There is a minumum mass for a planet below which splitting cannot occur
- Eject ability (triggered by key)
- Viruses (triggered by time)
    - (creates and destroys bodies)

### Destroys bodies
- Eat ability (triggered by collision)
- Devour ability (triggered by collision)
- Recombine ability (triggered by collision)
    - Implemet this as some sort of recombination countdown. Initially, just after splitting, the planets of a player strongly repel each other. Over time, as the timer counts down, the repulsion gets weaker. Eventually, the planets overlap, and the exact same code that handles devouring can be used to handle recombination (one planet of a playe simply devours the other)
- Viruses (triggered by time)
    - (creates and destroys bodies)


### smarter collision logic 
- The basics are similar to space invaders (project 4). Every time a body is generated, it needs to in some way be able to detect collisions


### Other
- Player control
    - Create a key register (an array/list of all the keys of interest). The key handler should only be responsible for updating this key register, and any function that involves controls will just read the key register. The keys of interest are defined in sdl_wrapper.h and sdl_wrapper.c
    - Maybe the key register can be a boolean array index by the enums themselves. So checking whether the space bar is pressed would be "if (state->key_register[SPACE_BAR])".
- Points
    - Sum of the masses of all the planets in a player
- adjust planet radius with mass
    - A square root relation? a log relation?
- leaderboard 
    - Text at the top right that does not interact with anything else in the scenepp
- Dumb bots
- Smart bots 
- Multiplayer: 2 players on same keyboard (WASD, arrows) 
- Skins/Themes




