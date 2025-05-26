#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "asset.h"
#include "asset_cache.h"
#include "collision.h"
#include "forces.h"
#include "sdl_wrapper.h"
#include "scenepp.h"
#include "handler.h"
#include "scene.h"
#include "state.h"
#include "config.h"

typedef struct state {
  scenepp_t *scenepp;
  double time; // Time since last pellet was generated
} state_t;

// Window Constants
const vector_t MIN = {0, 0};
const vector_t MAX = {1000, 500};

// PELLET constants
const size_t PELLET_RADIUS = 5;
const double PELLET_MASS = 1;
const double PELLET_RATE = 1.0;
const size_t INITIAL_PELLET_NUM = 30;
const size_t CIRC_NPOINTS = 20; // points to draw circle

// Math Constants
const double TWO_PI = 2*M_PI;

//List Intializer
// size_t INITIAL_CAPACITY = 5;

//Player_1 Constants
const color_t PLAYER_1_COLOR = {.red = 0.5, .green = 0.5, .blue = 0.5};


state_t *emscripten_init() {
  // asset_cache_init();
  sdl_init(MIN, MAX);
  
  state_t *state = malloc(sizeof(state_t));
  scenepp_t *scenepp = scenepp_init();
  state->scenepp = scenepp;
  state->time = 0;
  
  
  // Generate many random pellets
  for (size_t i = 0; i < INITIAL_PELLET_NUM; i++) {
    new_pellet_handler(state->scenepp);
  }

  

  // Spawn player
  // spawn_handler(scenepp, )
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

  // scene_tick -- handles collisions
  //timer_event_detector(state);
  // render all bodies in the scene
  //scenepp_tick(scenepp, time_since_last_tick());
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

// void reset_user_handler(body_t *body1, body_t *body2, vector_t axis, void *aux,
//                         double force_const) {
//   reset_user(body1);
// }

// void on_key(char key, key_event_type_t type, double held_time, state_t *state) {
//   body_t *froggy = scene_get_body(state->scene, 0);
//   vector_t translation = (vector_t){0, 0};
//   if (type == KEY_PRESSED && type != KEY_RELEASED) {
//     switch (key) {
//     case LEFT_ARROW:
//       translation.x = -H_STEP;
//       break;
//     case RIGHT_ARROW:
//       translation.x = H_STEP;
//       break;
//     case UP_ARROW:
//       translation.y = V_STEP;
//       break;
//     case DOWN_ARROW:
//       if (body_get_centroid(froggy).y > START_POS.y) {
//         translation.y = -V_STEP;
//       }
//       break;
//     }
//     vector_t new_centroid = vec_add(body_get_centroid(froggy), translation);
//     body_set_centroid(froggy, new_centroid);
//   }
// }