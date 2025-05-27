#ifndef __HANDLER_H__
#define __HANDLER_H__

#include "scene.h"
#include "scenepp.h"
#include "state.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Creates a circle-shaped body object
 *
 * Generates a circular body with the specified properties that can be
 * added to the game scene.
 *
 * @param center Vector representing the center position of the circle
 * @param radius The radius of the circle in game units
 * @param mass The mass of the body (affects physics interactions)
 * @param color The visual color of the circle
 * @return Pointer to the newly created body object
 */
list_t *make_circle(vector_t center, double radius);

/**
 * @brief Creates and adds a new pellet to the game scene
 *
 * Generates a pellet at a random location within the game boundaries
 * and adds it to the provided scene.
 *
 * @param scenepp Pointer to the scene++ object to add the pellet to
 */
void new_pellet_handler(scenepp_t *scenepp);

#endif // #ifndef __HANDLER_H__