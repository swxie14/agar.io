#ifndef __HANDLER_H__
#define __HANDLER_H__

#include "scene.h"
#include "scenepp.h"
#include "state.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * TODO: separate into a util.h/.c file and include that in handler.c and
 * player.c
 * @brief Creates a circle-shaped list_t of vectors
 *
 * @param center Vector representing the center position of the circle
 * @param radius The radius of the circle
 */
list_t *make_circle(vector_t center, double radius);

/**
 * @brief Creates and adds a new pellet to the scenepp
 *
 * Generates a pellet at a random location within the game boundaries
 * and adds it to the provided scenepp.
 */
void new_pellet_handler(scenepp_t *scenepp);

#endif // #ifndef __HANDLER_H__