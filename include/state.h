#ifndef __STATE_H__
#define __STATE_H__

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "math.h"
#include "scenepp.h"
#include "sdl_wrapper.h"

/**
 * Stores the demo state
 * Use this to store any variable needed every 'tick' of your demo
 */
typedef struct state {
  scenepp_t *scenepp;  // see scenepp.h for explanation
  double pellet_timer; // Time since last pellet was generated
  double virus_timer;
  bool key_register[16]; // this array can be indexed by the
                         // arrow_key_t enum because the first 8 keys
                         // in that enum correspond to movement keys
                         // For the movement keys, a value of true
                         // means that key is being held down. For the
                         // other keys, the value is only true during
                         // the one frame when the key is released.
  double clock;          // time since start in seconds
  SDL_Rect **leaderboard;        // leaderboard is a list of SDL_Rect pointers,
                          // the first element is the rectangle for the full
                          // leaderboard the rest are rectangles for each player
  TTF_Font *leaderboard_font; // font used for leaderboard text
} state_t;

/**
 * Initializes sdl as well as the variables needed
 * Creates and stores all necessary variables for the demo in a created state
 * variable Returns the pointer to this state (This is the state emscripten_main
 * and emscripten_free work with)
 */
state_t *emscripten_init();

/**
 * Called on each tick of the program
 * Updates the state variables and display as necessary, depending on the time
 * that has passed.
 *
 * @param state pointer to a state object with info about demo
 * @return a boolean representing whether the game/demo is over
 */
bool emscripten_main(state_t *state);

/**
 * Frees anything allocated in the demo
 * Should free everything in state as well as state itself.
 *
 * @param state pointer to a state object with info about demo
 */
void emscripten_free(state_t *state);

#endif // #ifndef __STATE_H__