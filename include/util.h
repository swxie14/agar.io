#ifndef __UTIL_H__
#define __UTIL_H__

#include <stdio.h>
#include <stdlib.h>

#include "config.h"
#include "scene.h"
#include "scenepp.h"
#include "state.h"



// This file contains helper methods that are used in various files

/**
 * @brief Creates a circle-shaped list_t of vectors
 *
 * @param center Vector representing the center position of the circle
 * @param radius The radius of the circle
 */
list_t *make_circle(vector_t center, double radius);


/**
 * Returns a random double between `low` and `high`.
 */
double rand_double(double low, double high);



#endif // #ifndef __UTIL_H__