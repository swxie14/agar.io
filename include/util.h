#ifndef __UTIL_H__
#define __UTIL_H__

#include "list.h"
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



#endif // #ifndef __UTIL_H__