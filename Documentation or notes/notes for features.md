## Overall notes
All code that creates new bodies should look somewhat similar, and all code that destroys bodies should look somewhat similar. They need to update the scene, update the player list, and update the collision_region_list. That is why a scenepp (scene plus plus) is used to handle those actions.

The overall program architecture is this. Every frame, emscripten main ensures that the detection functions run appropriately. Those detection functions, when detecting an event, call the appropriate handler functions, which largely correspond to features. Those handler functions, in turn, call the appropriate scenepp function to execute the required actions (for instance, the eject handler will, for each planet of a player, subtract mass and generate a new pellet at an appropriate location with an appropriate initial velocity).

The only difference between players and bots are in the move, split, and eject features, in that for a player those features are triggered by keys, while for a bot those features are triggered by an algorithm based on current state and surroundings etc.


## Program architecture
### Three detection functions
These detection function are run every frame. When an event is detected, they call the appropriate handler function
- timer
- covering
    - Loops through all planets in the scene and checks if the planet covers anything else. If so, the appropriate handler is called.
    - Calls the appropriate collision handler based on the types of the two bodies involved (eg planet with pellet is eat, planet with planet is devour/recombine)
    - The only collisions that matter are those of planets with other bodies (i.e. we don't care about the collision of a pellet with a pellet, or a virus with a pellet etc). Therefore, the collision function can detect collisions by looping through just planets. Maybe call the overall "circle overlapping circle" collision detection function something like "cover_detection". In other words, eat, devour, and recombine are all subsets of cover.
- key

### Various handler functions
These handler functions are called by the detection function. They appropriately call scenepp function to execute the required actions
- new_pellet_handler()
- split_handler(player_t player)
- eject_handler(player_t player)
- The following three are basically the same
    - eat_handler(body_t planet, body_t pellet)
    - devour_handler(body_t bigger_planet, body_t smaller_planet)
    - recombine_handler(body_t bigger_planet, body_t smaller_planet)
- viruse_handler(body_t planet, body_t virus)

## Features
### Features that create new bodies
- pellet generation (triggered by time)
- Split ability (triggered by key / virus)
    - There is a minumum mass for a planet below which splitting cannot occur
- Eject ability (triggered by key)
- Viruses (triggered by time)
    - (creates and destroys bodies)

### Features that destroy bodies
- Eat ability (triggered by collision)
- Devour ability (triggered by collision)
- Recombine ability (triggered by collision)
    - Implemet this as some sort of recombination countdown. Initially, just after splitting, the planets of a player strongly repel each other. Over time, as the timer counts down, the repulsion gets weaker. Eventually, the planets overlap, and the exact same code that handles devouring can be used to handle recombination (one planet of a playe simply devours the other)
- Viruses (triggered by time)
    - (creates and destroys bodies)

### smarter collision logic 
- The basics collision logic is just to, for each planet, loop through evey other body in the scene and detect collisions.
- The smarter collision logic involves splitting the screen up into a grid and storing a pointer to each body in the appropriate space in that grid. This way, for each planet, we only have to loop through every body in the appropriate nearby grid regions. We call this the collision_region_list


### Other features
- Player control
    - Create a key register (an array/list of all the keys of interest) for the movement keys. The key handler should only be responsible for updating this key register, and any function that involves controls will just read the key register. The keys of interest are defined in sdl_wrapper.h and sdl_wrapper.c
    - Maybe the key register can be a boolean array index by the enums themselves. So checking whether the space bar is pressed would be "if (state->key_register[LEFT_ARROW])".
    - The ability keys are still just activated on the press rather than on the hold (eg splitting should only be triggered on the press of the SPACE_BAR)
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




