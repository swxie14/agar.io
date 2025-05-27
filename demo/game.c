#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "asset.h"
#include "asset_cache.h"
#include "collision.h"
#include "config.h"
#include "forces.h"
#include "handler.h"
#include "player.h"
#include "scene.h"
#include "scenepp.h"
#include "sdl_wrapper.h"
#include "state.h"

// All constants in the whole project are defined here, and config.h is used
// to allow any file which includes it to access theses constants

// Visualization constants
const size_t CIRC_NPOINTS = 20;   // Number of points to draw circle
const vector_t MIN = {0, 0};      // Bottom left corner of the scene
const vector_t MAX = {1000, 500}; // Top right corner of the scene


// Pellet constants
const size_t PELLET_RADIUS = 5;
const double PELLET_MASS = 1;
const size_t INITIAL_PELLET_NUM = 10; // Initial number of pellets
const double PELLET_RATE = 1;

// Planet constants
const double INITIAL_RECOMBINATION_TIMER = 0;

// Player constants
const size_t NUM_PLAYERS = 1;
const color_t PLAYER_0_COLOR = {.red = 0.5, .green = 0.5, .blue = 0.5};
const size_t INITIAL_PLAYER_RADIUS = 20;
const double INITIAL_PLAYER_MASS = 100;

// control constants
const size_t NUM_MOVEMENT_KEYS = 8;

// Additional constants
const double INITIAL_LIST_CAPACITY = 10; // Initial capacity for lists
const double RADIUS_SCALE = 1;

typedef struct state {
  scenepp_t *scenepp;
  double time;                   // Time since last pellet was generated
  bool movement_key_register[8]; // this array can be indexed by the arrow_key_t
                                 // enum because the first 8 keys in that enum
                                 // correspond to movement keys
} state_t;

state_t *emscripten_init() {
  // asset_cache_init();
  sdl_init(MIN, MAX);

  state_t *state = malloc(sizeof(state_t));
  scenepp_t *scenepp = scenepp_init();
  state->scenepp = scenepp;
  state->time = 0;
  for (size_t i = 0; i < NUM_MOVEMENT_KEYS; i++) {
    state->movement_key_register[i] = false;
  }

  // Generate many random pellets
  for (size_t i = 0; i < INITIAL_PELLET_NUM; i++) {
    new_pellet_handler(state->scenepp);
  }

  // Spawn players
  for (size_t i = 0; i < NUM_PLAYERS; i++) {
    player_t *player = (player_t *)list_get(state->scenepp->player_list, i);
    player_spawn(state->scenepp, player, (vector_t){.x = 500, .y = 250});
  }
  
  printf("emscripten_init complete\n");
  return state;
}

bool emscripten_main(state_t *state) {
  scenepp_t *scenepp = state->scenepp;
  sdl_clear();
  double dt = time_since_last_tick();
  state->time += dt;
  if (state->time >= PELLET_RATE) {
    new_pellet_handler(state->scenepp);
    state->time = 0; // Reset time after generating a pellet
  }

  // scenepp_tick(scenepp, time_since_last_tick());
  sdl_render_scene(scenepp->scene);
  return false;
}

void emscripten_free(state_t *state) {
  scenepp_free(state->scenepp);
  // list_free(asset_get_asset_list());
  // asset_cache_destroy();
  free(state);
}

// void reset_user(body_t *body) { body_set_centroid(body, RESET_POS); }

// void reset_user_handler(body_t *body1, body_t *body2, vector_t axis, void
// *aux,
//                         double force_const) {
//   reset_user(body1);
// }
