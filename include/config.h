#ifndef CONFIG_H
#define CONFIG_H
#include "color.h"
#include "vector.h"
#include <stddef.h>

// This file exists to allow constants to be accessed by various files
// See game.c for values and meanings

// Visualization constants
extern const size_t CIRC_NPOINTS;
extern const vector_t MIN;
extern const vector_t MAX;

// Pellet constants
extern const size_t PELLET_RADIUS;
extern const double PELLET_MASS;

// Planet constants
extern const double INITIAL_RECOMBINATION_TIMER;

// Player constants
extern const size_t NUM_PLAYERS;
extern const color_t PLAYER_0_COLOR;
extern const size_t INITIAL_PLAYER_RADIUS;
extern const double INITIAL_PLAYER_MASS;

// control constants
extern const size_t NUM_MOVEMENT_KEYS;

// Additional constants
extern const double INITIAL_LIST_CAPACITY;
extern const double RADIUS_SCALE;

#endif // CONFIG_H