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
const double PELLET_MASS = 1.0;       // The fixed pellet mass
const size_t INITIAL_PELLET_NUM = 70; // Initiasl number of pellets
const double PELLET_RATE = 1; // Rate of pellet spawning in seconds/pellet
const double EJECT_MASS = 10.0;
const double EJECT_DRAG_CONSTANT = 20.0;
const double EJECT_VELOCITY = 300.0;
const double MIN_EJECT_MASS = 3 * EJECT_MASS;
const vector_t DEFAULT_EJECT_DIR = {1, 0};

// Virus constants
const double VIRUS_MASS = 80.0;
const double VIRUS_RATE = 10;
const size_t MAX_VIRUS_THRESHOLD = 5;

// Bot Constants
const size_t NUM_DUMB_BOTS = 5;                         // Dumb bot players
const size_t NUM_SMART_BOTS = 3;                        // Smart bot players
const size_t NUM_BOTS = NUM_DUMB_BOTS + NUM_SMART_BOTS; // Total number of bots
const double SMART_BOT_SPLIT_DISTANCE =
    50; // Distance from target for bot to split
const double SMART_BOT_TARGET_DISTANCE =
    150; // Distance from target for bot to target
const double TARGET_MASS_THRESHOLD = 0.8; // Fraction of bot's mass for bot to
                                          // consider targetting another player

// Player constants
const size_t NUM_USERS = 2; // Human controlled players
const size_t NUM_PLAYERS =
    NUM_USERS + NUM_BOTS; // Total number of players in the game
const color_t PLAYER_0_COLOR = {.red = 0.8, .green = 0.0, .blue = 0.0};
const color_t PLAYER_1_COLOR = {.red = 0.0, .green = 0.0, .blue = 0.8};
const double INITIAL_PLAYER_MASS =
    10; // The initial mass of the singular planet when a player spawns

// Planet constants
const double INITIAL_RECOMBINATION_TIMER = 0;
const double MIN_SPLIT_MASS = 2 * INITIAL_PLAYER_MASS; // Minimum mass to split

// Player movement constants
const double PLAYER_ACCELERATION = 300;
const double TERMINAL_VELOCITY_BASE = 50;
const double TERMINAL_VELOCITY_DROPOFF = 10;
const double WALL_REPULSION_SCALE = 200;
const double SPLIT_SPEED = 400;

// control constants
const size_t NUM_MOVEMENT_KEYS = 8; // number of movement keys
const size_t NUM_KEYS = 16; // The number of keys that have functionality

// Leaderboard constants
const vector_t LEADERBOARD_POS = {850, 0};
const vector_t LEADERBOARD_SIZE = {150,
                                   200}; // Size of the leaderboard rectangle
const char *LEADERBOARD_FONT_PATH = "assets/Roboto-Regular.ttf";
const color_t LEADERBOARD_FONT_COLOR = (color_t){1, 1, 1};
const char *LEADERBOARD_IMG_PATH = "assets/leaderboard.png";
const size_t LEADERBOARD_MAX_PLAYERS =
    7; // Maximum number of players to display on leaderboard
const size_t LEADERBOARD_FONT_SIZE = 24; // Font size for leaderboard text
const size_t LEADERBOARD_MAX_TEXT_LENGTH =
    50; // Max length of text in leaderboard per player

// Additional constants
const double INITIAL_LIST_CAPACITY = 10; // Initial capacity for all lists
const double RADIUS_SCALE = 3;           // coefficient used in mass_to_radius

const vector_t UNIT_VEC_UP = {0, 1};
const vector_t UNIT_VEC_LEFT = {-1, 0};
const vector_t UNIT_VEC_DOWN = {0, -1};
const vector_t UNIT_VEC_RIGHT = {1, 0};

// Image paths
const char *PLAYER0_PATH = "assets/planet0.png";
const char *PLAYER1_PATH = "assets/planet1.png";
const char *BOT_PATH = "assets/bot.png";
const char *STAR_PATH = "assets/star.png";
const char *VIRUS_PATH = "assets/virus.png";
const char *BACKGROUND_PATH = "assets/agario-background.png";

/**
 * Initialises the game of agario, storing all objects in the returned state_t.
 * Performs, in order: sdl_init, scenepp_init, state->time init,
 * state->key_register init, pellets init (makes various pellets
 * at random locations), player spawn (makes one planet per player at a random
 * location).
 */
state_t *emscripten_init() {
  asset_cache_init();
  asset_reset_asset_list(); // this is required to make body remove work
  sdl_init(MIN, MAX);
  sdl_on_key((key_handler_t)on_key);

  state_t *state = malloc(sizeof(state_t));
  scenepp_t *scenepp = scenepp_init();
  state->scenepp = scenepp;
  state->pellet_timer = 0;
  state->virus_timer = 0;
  for (size_t i = 0; i < NUM_KEYS; i++) {
    state->key_register[i] = false;
  }
  state->clock = 0;

  SDL_Rect rect = (SDL_Rect){.x = MIN.x, .y = MIN.y, .w = MAX.x, .h = MAX.y};
  asset_make_image(BACKGROUND_PATH, rect);

  // Generate many random pellets
  for (size_t i = 0; i < INITIAL_PELLET_NUM; i++) {
    new_pellet_handler(state->scenepp);
  }

  // Spawn players
  for (size_t i = 0; i < NUM_PLAYERS; i++) {
    player_t *player = (player_t *)list_get(state->scenepp->player_list, i);
    player_spawn(state->scenepp, player);
  }

  // Set up leaderboard
  size_t num_leaderboard_players = NUM_PLAYERS < LEADERBOARD_MAX_PLAYERS
                                       ? NUM_PLAYERS
                                       : LEADERBOARD_MAX_PLAYERS;
  state->leaderboard =
      malloc(sizeof(SDL_Rect *) * (num_leaderboard_players + 1));
  // First element is the full leaderboard rectangle
  state->leaderboard[0] = sdl_get_rect(LEADERBOARD_POS.x, LEADERBOARD_POS.y,
                                       LEADERBOARD_SIZE.x, LEADERBOARD_SIZE.y);
  asset_make_image(LEADERBOARD_IMG_PATH, *state->leaderboard[0]);

  // The rest are rectangles for each player
  size_t size_per_player = (LEADERBOARD_SIZE.y) / num_leaderboard_players;
  for (size_t i = 1; i <= num_leaderboard_players; i++) {
    state->leaderboard[i] = sdl_get_rect(
        LEADERBOARD_POS.x, LEADERBOARD_POS.y + (i - 1) * size_per_player,
        MAX.x - LEADERBOARD_POS.x, size_per_player);
  }

  return state;
}

bool emscripten_main(state_t *state) {
  scenepp_t *scenepp = state->scenepp;

  // update times
  double dt = time_since_last_tick();
  state->pellet_timer += dt;
  state->virus_timer += dt;
  state->clock += dt;

  // generate new pellet if needed
  if (state->pellet_timer >= PELLET_RATE) {
    new_pellet_handler(state->scenepp);
    state->pellet_timer = 0;
  }

  if (state->virus_timer >= VIRUS_RATE) {
    size_t num_bodies = scenepp_bodies(state->scenepp);
    size_t num_viruses = 0;
    for (size_t i = 0; i < num_bodies; i++) {
      body_t *body = scenepp_get_body(scenepp, i);
      if (((body_info_t *)body_get_info(body))->type == VIRUS) {
        num_viruses++;
      }
    }
    if (num_viruses < MAX_VIRUS_THRESHOLD) {
      new_virus_handler(state->scenepp);
      state->virus_timer = 0;
    }
  }
  // apply player movement controls
  user_key_updater(state);

  // eat, devour, recombine, virus
  cover_detector(state->scenepp);

  // update bots
  bot_action_generator(scenepp); // bot logic relies on this being the last
                                 // thing called by emscripten_main before
                                 // scenepp_tick runs to prevent any of the
                                 // bots' targets from being freed without it
                                 // knowing

  sdl_render_scene(scenepp->scene);

  // update scenepp
  scenepp_tick(scenepp, dt);

  sdl_render_scene(scenepp->scene);

  // update leaderboard display
  update_leaderboard(state->leaderboard, scenepp);

  player_respawn_if_needed(scenepp);

  // game never ends
  return false;
}

void emscripten_free(state_t *state) {
  scenepp_free(state->scenepp);
  asset_cache_destroy();
  list_free(asset_get_asset_list()); // Free the asset list

  // Free the leaderboard
  size_t leaderboard_size = NUM_PLAYERS < LEADERBOARD_MAX_PLAYERS
                                ? NUM_PLAYERS
                                : LEADERBOARD_MAX_PLAYERS;
  for (size_t i = 0; i < leaderboard_size + 1; i++) {
    SDL_Rect *rect = state->leaderboard[i];
    if (rect != NULL) {
      free(rect); // Free each rectangle
    }
  }
  free(state->leaderboard);

  free(state);
}
