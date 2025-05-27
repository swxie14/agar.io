#ifndef CONFIG_H
#define CONFIG_H
#include "color.h"
#include "vector.h"
#include <stddef.h>

// Visualization constants
extern const size_t CIRC_NPOINTS; // Number of points to draw circle
extern const vector_t MIN;
extern const vector_t MAX;        // Maximum vector for the scene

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
extern const double INITIAL_LIST_CAPACITY; // Initial capacity for lists
extern const double RADIUS_SCALE; // The coefficient in radius calculation

#endif // CONFIG_H