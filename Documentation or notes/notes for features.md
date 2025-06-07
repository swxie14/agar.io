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
- void new_pellet_handler(scenepp_t *scenepp)
- void new_virus_handler(scenepp_t *scenepp)
- void split_handler(scenepp_t *scenepp, player_t *player)
- void eject_handler(scenepp_t *scenepp, player_t *player)
- The following three are basically the same
    - void eat_handler(scenepp_t *scenepp, body_t *planet, body_t *pellet)
    - void devour_handler(scenepp_t *scenepp, body_t *bigger_planet, body_t *smaller_planet)
    - void recombine_handler(scenepp_t *scenepp, body_t *bigger_planet, body_t *smaller_planet)
- void virus_handler(scenepp_t *scenepp, body_t *planet, body_t *virus)
- void spawn_handler(scenepp_t *scenepp, player_t *player)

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
    - Actually though, to avoid instant recombination upon splitting, impliment the recombine_handler (or perhaps the general cover handler) to do nothing unless the recombination_timer of both bodies are 0
- Viruses (triggered by time)
    - (creates and destroys bodies)

### Note on generalisations
#### eject and virus
The eject and virus handlers can be generalised by using a common void eject_from_planet(scenepp_t *scenepp, body_t *planet) which ejects one pellet from just one body. The eject handler calls eject_from_planet on all of the player's planets (ejecting the pellets in the current travel direction) while the virus handler, after destroying the virus, calls eject_from_planet multiple times on the same planet (ejecting various pellets in various directions).

#### eat, devour, recombine, and virus
All three of those involve deleting one body and making another bigger. Can call a common void consume(scenepp_t *scenepp, body_t *consumer, body_t *consumed)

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


## Example Handler function outline
The below is not supposed to be fully rigourous code, but just an example
```c
/** 
 * Handles the splitting of every body (planet) within a player. For each sufficiently large
 * body in the player, performs splitting by halving the mass of the body and creating
 * a copy that has a large initial velocity in the direction of the body's current velocity
 * 
 * @param scenepp the scenepp containing everything in the game
 * @param player the player which needs to split
 */
void split_handler(scenepp_t *scenepp, player_t *player) {
    list_t *planet_list = player->planet_list
    // cache this now so that splitting doesn't happen to any of the new bodies that
    // get added to the end of the list of bodies within the player
    size_t num_bodies_at_start = player->num_bodies; 

    // Loop through all planets and split
    for (size_t i = 0; i < num_bodies_at_start; i++) {
        body_t *current_planet = list_get(planet_list, i);
        if (current_planet->info.radius >= MIN_SPLIT_RADIUS) {
            // First, halve the current body's mass

            // The below function edits the `mass` field of the body struct, edits the `radius` field
            // within struct at the `info` field of the body struct, and also edits the     !!!!!!!! Problem (would I have to have to make copy 
                                                                                                //  and delete old body?)
            // vector list of the body struct to reflect the changed radius
            planet_set_mass(current_planet, current_planet->mass / 2);
            current_planet->recombination_timer = RECOMBINATION_TIME // a timer that counts down

            // Then, perform the general procedure of creating and adding a new body

            // First, create the body_t
            body_t *daughter_planet = body_copy(current_planet); 
            
            // Then, set the appropriate position and velocity
            vector_t current_position = body_get_centroid(current_planet);
            vector_t current_velocity = body_get_velocity(current_planet);
            vector_t current_direction = vec_normalize(current_velocity);
            //body_set_velocity(daughter_planet, vec_multiply(SPLIT_SPEED, current_direction));
            // need a displacement, otherwise there would be instant recombination (actually, make recombination not happen unless recombination_timer is 0?)
            body_set_centroid(daughter_planet, vec_add(current_position, vec_multiply(SPLIT_DISPLACEMENT, current_direction))); 
            
            // Finally, add it to the scenepp
            scenepp_add_body(scenepp, daughter_planet);
            // scenepp_add_body does at least the following
                // add the body to the appropriate player inside the scenepp's player_list based on the body's info's player_ID
                // add the body to the appropriate collision region inside the scenepp's collision region list based on the body's centroid
                // add a repulsive force creator between this body and all others within the player
                // (?) add a force creator between this body and the wall
        }
    }
}

```

## Potential complete definitions of custom structs
```c
typedef struct state {
    scenepp_t *scenepp;
    // movement key register
    // pellet and virus spawn timer
} state_t;
```

```c
// Our extension of scene. Basically all actions should be achieveable with just scenepp_add_body, scenepp_remove_body, and scenepp_tick.
// I believe all the fields in this struct can be private.
typedef struct scenepp {
    scene_t *scene;         // Internally stores and owns all bodies in the game. scene_free will free them all at the end
    list_t *player_list;    // a list of player_t; number of players doesn't change throughout the game
    list_t *collision_list; // some sort of way to store which region of the screen each body is in
                            // Each element of this list is a list of body_t
                            // Make into a 2D array?
} scenepp_t;
```

```c
// A struct holding a list of pointers to all the planets belonging to a player, along with other relevant information
typedef struct player {
    size_t player_ID;       // This should equal the index of this player's position within the player_list
    list_t *planet_list;    // a list of *body_t. These pointers point to but do not own (and thus do not have to free) all the
                            // planets (bodies) in the game beloinging to the player
    color_t player_color;   // The color to which all new planets of this player should be assigned
} player_t;
```

```c
// For smarter collision logic. Some way of storing which region of the screen each body belongs to.
// scenepp_tick moves the bodies, which might cause them to cross a region boundary. scenepp_tick must
// therefore also reassign each body to its appropriate region boundary
typedef struct collision? {
    ?
} collision_t;
```

```c
// The possible type of each body
typedef enum {
    PELLET,
    PLANET,
    VIRUS
} body_type_t;

// Additional information. Assigned to the `info` field of each body
typedef struct body_info {
    body_type_t type;
    // Add some sort of indication of collision region here
        // either index to the correct region or maybe some sort of pointer?
        // Actually, that's not necessary. Its less error prone to quickly recompute it every frame rather than trusting a stored number.
    double radius
} body_info_t;

// Extra information specific to planets. Inherits from body_info_t
typedef struct planet_info {
    body_info_t base;
    size_t player_ID;    // This should equal the index of this planet's player's position within the player_list
    double recombination_timer;     // A timer that counts down. Recombination only allowed when timer is 0
} planet_info_t;
```



## custom funcitons to write
This list is by no means complete yet:
- planet_set_mass(body_t *planet, double new_mass)
    - calculates the new_radius based on new_mass
    - creates a new list_t of vectors with the appropriate radius
    - creates a new body with all the updated parameters
    - does *planet = *new_planet (overwriting the previous planet)
    - frees new_planet
- body_copy
    - and thus: info_copy
- player_spawn(scenepp, player_ID)
    - calls scenepp_add_body and makes a new minium size body at a random location
- respawn_dead_players(scenepp)
    - loops through all players in the scenepp and, if they have no planets left, calls spawn_handler


## Questions
- (Answered) How to change the radius of a circular body? Is there anything better than just editting the list of vectors within the body?
    - Nevermind, editting the list of vectors is not even possible
    - Maybe make each planet have flag called is_mass_changed in its info and, at the end of scenepp_tick, go through all planets and actually remake those bodies with the correct radius?
    - Actually that's less efficient then just calling an update radius function whenever the mass is changed
    - Efficiency is not too important with this function, because mass changes only happen rarely per frame.
    - Answer: yes, just delete the body and make a new one every time.
- (Answered) How to remove body upon devouring?
    - The devour handler takes as argument just the scenepp and the two planets (bodies).
    - Tell the scenepp to remove the devoured body just by passing in the body?
        - body_remove(planet) is sufficient to remove it from the scene (scene_tick will look at all bodies and remove if flag is set)
        - An O(n) search will be required through the planet_list within the player_t and through the collision_region.
            - The centroid vector probably sufficiently acts as a unique identifyer for bodies
            - No, the scenepp_remove_body function is given a pointer to the body, and you can simply compare that pointer to the pointers in the planet_list or collision_region_list
- (Answered) Is it possible to have both the list within the scene and a planet_list (within a player_t within the player_list) to point to the same body?
    - How do we correctly remove a body from the scene and detach the two additional pointers coming from the two lists (simply list_remove)?
    - If the scene is supposed to own and free the body, how do we correclty free planet_list?
        - I guess we simply do nothing with the pointer returned by list_remove
- File organisation?
    - file for the scenepp functions
    - file for the various handler functions
    - file for the bots
    - separate files for player_t (used by scenepp)
    - what about a function like planet_set_mass(body_t planet, double new_mass);
- (Answered) How to do repulsion between planets and wall?
    - How come scene.h has "typedef void (*force_creator_t)(void *aux, list_t *bodies);", but forces.h has creaters like "void create_newtonian_gravity(scene_t *scene, double G, body_t *body1, body_t *body2);"? I can't imagine C automatically treates body1 and body2 as a list_t *bodies.
    - create_newtonian_gravity internally puts the two bodies into a list and then calls scene_add_force_creator.
    - This means that force creators on one body are possible, and we can use those for the wall repulsion and the drag force.s
    

## Emscripten outlines outline

### emscripten_init
```c
void emscripten_init(state_t *state) {
    scenepp_t *scenepp = state->scenepp;

    // timer event detector
    timer_event_detector(state_t *state);
        // generates new pellet or virus if needed
    
    // movement key detector
    movement_key_detector()
        // applies thrusts to the planets based on key_register

    scenepp_tick(scenepp_t *scenepp)
        scene_tick
        collision_region_update
        detect coverings, calling any detection functions if needed
    
    respawn_dead_players(scenepp_t *scenepp)
        loops through the player list and respawns any 
        spawn_handler
}
```

### emscripten_main
```c
void emscripten_main(state_t *state) {
    scenepp_t *scenepp = state->scenepp;

    // timer event detector
    timer_event_detector(state_t *state);
        // generates new pellet or virus if needed
    
    // movement key detector
    movement_key_detector()
        // applies thrusts to the planets based on key_register

    scenepp_tick(scenepp_t *scenepp)
        scene_tick
        collision_region_update
        detect coverings, calling any detection functions if needed
    
    respawn_dead_players(scenepp_t *scenepp)
        loops through the player list and respawns any with no bodies
        spawn_handler
}
```

## Player movement
- Detection
    - For the user, detection of movement keys is done by on_keys and the state of all the movement keys are stored in a key register in state. Other ability keys are not stored, and the appropriate handlers are simply called that tick
    - For bots, the algorithm run every frame computes the necessary actions, including movement direction and actions
- Handling
    - Something that somehow enacts player movement for both users and bots should be run every frame.

Note: separate to the thrust, all planets are assigned a force_creator at the start which constantly applies drag opposite to velocity. thrust and drag result in a terminal velocity

- possible ways of enacting player movement that work for both users and bots
    1. Direct call to body_add_force
        - For users, a function in emscripten_main looks at the key register and directly calls body_add_force with all the right parameters. For bots, the bot algorithms themselves directly call body_add_force    
        - This is probably bad practice. The control generation should be completely separated from the control implementation. The bot shoudn't be allowed to set its own force, but rather only its own direction
    2. Some sort of player_set_direction function, corresponding to a variable in each player_t
        - For users, a function in emscripten_main looks at the key register and calls player_set_direction. For bots, the bot algorithms call call player_set_direction. scenepp_tick then looks at all the directions in each player_t and calls body_add_force to apply the appropriate forces each frame
        - Do something similar as above for other abilities? (as in, have a variable in each player_t which the key_handler/bot algorithm can set and having scenepp_tick actually call the corresponding handlers, rather than allowing the key_handler/bot algorithm to call the handlers themselves)
    3. Use force creators
        - Whenever a new planet is made, it is assigned a force_creator which generates thrust (as a function of mass or radius) every frame. The force_creator knows the thrust direction because it somehow has access to the movement key register within state
            - How to give force creator that access? maybe passed in as a pointer to the register as aux?
            - What about bots? They don't have a key_register, so create a separate thing in state to somehow indicate to the force    creators what to do with bots? A list of vectors indicating direction for each bot?

- conclusion after discussion with Zach: A mixture of option 2 and 3
    - For users, a function in emscripten_main looks at the key register and calls player_set_direction. For bots, the bot algorithms call call player_set_direction. 
    - player_set_direction sets a vector field inside the player_t
    - Back when each planet of that player was created, a force creator was attached to them. This force creator was passed a void *aux which is a pointer to the vec within the player_t
    - scene_tick therefore automatically applies the thrust force based on the direction pointed to by aux and the body's mass
    
    - 

    - other abilities? (direct call to handler?)



## Questions v2
- how to change window size (have to change both MIN, MAX and separate constants in sdl_wrapper.c?)
    - Yes just changing both should be fine
    - Done
- how to delete collision.h/.c without breaking make
    - Just update make file
- delete force_creator_t in scenepp.h?
    - yes
    - Done

## Issue log
- Issue: game crashes with error "Cannot enlarge memory, requested 2147819520 bytes, but the limit is 2147483648 bytes!" and "AddressSanitizer: out of memory: allocator is trying to allocate 0x10 bytes" after about 3 mins
    - 2100000000 bytes / 3 minutes / 60 seconds / 60 frames per second = 194000 bytes/frame
    - memory leak? I feel like the cover algorithm is the only thing that would be running so much
    - 5:48 time before exception thrown;
    - 5:50 time before exception thrown; only eating and devouring
- Bug found in bots functionality
    - Error message 1:
        ==42==ERROR: AddressSanitizer: heap-use-after-free on address 0x622c4670 at pc 0x00006c9c bp 0x12974b80 sp 0x12974b8c
        game.js:2725 READ of size 1 at 0x622c4670 thread T0
            #0 0x6c9c in body_is_removed ../../../../mfchen/cs3-25/project06-draft/library/body.c:212:51
        
        game.js:2725 0x622c4670 is located 112 bytes inside of 128-byte region [0x622c4600,0x622c4680)
        game.js:2725 freed by thread T0 here:
            #0 0xbd34d in free ../../../../blank/emsdk/upstream/emscripten/system/lib/compiler-rt/lib/asan/asan_malloc_linux.cpp:52:3
            #1 0x6f80 in body_free ../../../../mfchen/cs3-25/project06-draft/library/body.c:220:3
            ...

        game.js:2725 previously allocated by thread T0 here:
        #0 0xbd4de in malloc ../../../../blank/emsdk/upstream/emscripten/system/lib/compiler-rt/lib/asan/asan_malloc_linux.cpp:68:3
        #1 0x4523 in body_init_with_info ../../../../mfchen/cs3-25/project06-draft/library/body.c:105:18
        #2 0x9412f in planet_spawn ../library/util.c:48:7
        #3 0x936a0 in player_spawn ../library/player.c:38:3
        #4 0x91eb9 in player_respawn_if_needed ../library/handler.c:234:7
        ...

    - Seems like some planet that was respqwned has been freed, but some function called body_is_removed on the old pointer. The debug output gave no trace as to what called body_is_removed. I will look through all calls of body_is_removed.
    - Problem identified: in handler.c in bot_action_generator, the body pointed to by bot->target can be freed by scene_tick. However, there is no logic to in bot_action_generator to reset the bot->target to NULL when it detects that the target is about to be removed. Therefore, add that to fix the issue.
    - Implemented those changed and ran game.
    - When one bot ate both user0 and another bot at the same time (not sure if they were very close or in the exact same frame), errors came back.
    - Error message 2:
        - Error 2.1: "library/sdl_wrapper.c:214:19: runtime error: 105194 is outside the range of representable values of type 'short'", so something to do with colour
        - Error 2.2: same error as Error message 1.
            - problem identified: picking new target does not check if body removed. Therefore, add checks for body_removed before setting it as the target
            - That seems to have fixed the issue
            - Couldnt reproduce error 2.1 after this

    - Nevermind. Merged and the exact same error happens. It happens preciesly when a bot (?or player in general?) devours two bodies (? or two distict players? or one user and one bot?) at once. See my (Daniel's) video evidence from Jun 5.
        - New hypothesis: Consider a bot that has a user at its target and hovers over it but does not have enough radius to devour it. When a bigger planet comes to devour both players, devouring them in the same frame, the usual resetting of the bot's target when its target is removed does not happen. This is because of the continue statement when the planet list size of the bot is 0, skipping the nullification of its target. Therefore, move the target nullification to above the continue statement.
        - Yes, that fixed it. See my "bot devour fixed.mov" screen recording


## Zach Jun 6 notes
- fixed several bugs caused by bodies being accessed without checking if they have been removed first
- added leaderboard text & text font to assets
