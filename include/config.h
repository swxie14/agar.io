#ifndef CONFIG_H
#define CONFIG_H

#include <stddef.h>

#include "color.h"
#include "sdl_wrapper.h"
#include "vector.h"

// This file exists to allow constants to be accessed by various files
// See game.c for values and meanings

// Visualization constants
extern const size_t CIRC_NPOINTS;
extern const vector_t MIN;
extern const vector_t MAX;

// Pellet constants
extern const double PELLET_MASS;
extern const double EJECT_MASS;
extern const double EJECT_DRAG_CONSTANT;
extern const double EJECT_VELOCITY;
extern const double MIN_EJECT_MASS;
extern const vector_t DEFAULT_EJECT_DIR;

// Virus constants
extern const double VIRUS_MASS;
extern const double VIRUS_RATE;
extern const size_t MAX_VIRUS_THRESHOLD;

// Bot Constants
extern const size_t NUM_DUMB_BOTS;  // Dumb bot players
extern const size_t NUM_SMART_BOTS; // Smart bot players
extern const size_t NUM_BOTS;       // Total number of bots
extern const double
    SMART_BOT_SPLIT_DISTANCE; // Distance at which smart bots can split
extern const double SMART_BOT_TARGET_DISTANCE;
extern const double TARGET_MASS_THRESHOLD;

// Player constants
extern const size_t NUM_USERS; // Human controlled players
extern const size_t NUM_PLAYERS;
extern const color_t PLAYER_0_COLOR;
extern const color_t PLAYER_1_COLOR;
extern const double INITIAL_PLAYER_MASS;

// Planet constants
extern const double INITIAL_RECOMBINATION_TIMER;
extern const double MIN_SPLIT_MASS;

// Player movement constants
extern const double PLAYER_ACCELERATION;
extern const double TERMINAL_VELOCITY_BASE;
extern const double TERMINAL_VELOCITY_DROPOFF;
extern const double WALL_REPULSION_SCALE;
extern const double SPLIT_SPEED;
extern const double RECOMBINATION_ATTRACTION;
extern const double RECOMBINATION_REPULSION;

// control constants
extern const size_t NUM_MOVEMENT_KEYS;
extern const size_t NUM_KEYS;

// leaderboard constants
extern const vector_t LEADERBOARD_POS;
extern const char *LEADERBOARD_FONT_PATH;
extern const color_t LEADERBOARD_FONT_COLOR;
extern const char *LEADERBOARD_IMG_PATH;
extern const size_t LEADERBOARD_MAX_PLAYERS;
extern const size_t LEADERBOARD_FONT_SIZE;
extern const size_t LEADERBOARD_MAX_TEXT_LENGTH;

// Additional constants
extern const double INITIAL_LIST_CAPACITY;
extern const double RADIUS_SCALE;

extern const vector_t UNIT_VEC_UP;

extern const vector_t UNIT_VEC_LEFT;
extern const vector_t UNIT_VEC_DOWN;
extern const vector_t UNIT_VEC_RIGHT;

// Image paths
extern const char *PLAYER0_PATH;
extern const char *PLAYER1_PATH;
extern const char *BOT_PATH;
extern const char *STAR_PATH;
extern const char *VIRUS_PATH;
extern const char *BACKGROUND_PATH;

#endif // CONFIG_H