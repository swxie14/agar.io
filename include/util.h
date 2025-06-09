#ifndef __UTIL_H__
#define __UTIL_H__

#include "body.h"
#include "color.h"
#include "list.h"
#include "scenepp.h"
#include "vector.h"

// This file contains helper methods that are used in various files

/**
 * Returns a random double between `low` and `high`.
 */
double rand_double(double low, double high);

/**
 * The definition of how mass should be converted to radius for all bodies
 * in this game. Whenever a body is spawned or its mass changes, this function
 * is needed to calculate its new radius. Result is scaled by the RADIUS_SCALE
 * constant.
 */
double mass_to_radius(double mass);

/**
 * @brief Creates a circle-shaped list_t of vectors
 *
 * @param center Vector representing the center position of the circle
 * @param radius The radius of the circle
 */
list_t *make_circle(vector_t center, double radius);

/**
 * Adds a planet to the scenepp with the provided parameters and assigns the
 * following force creators:
 * - thrust
 * - drag
 * - wall repulsion
 * - recombination force (to every other planet in the player)
 */
void planet_spawn(scenepp_t *scenepp, double mass, size_t player_ID,
                  double recombination_timer, double mass_to_add, color_t color,
                  vector_t pos, vector_t vel);

#endif // #ifndef __UTIL_H__