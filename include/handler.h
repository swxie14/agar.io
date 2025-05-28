#ifndef __HANDLER_H__
#define __HANDLER_H__

#include "scene.h"
#include "scenepp.h"
#include "state.h"
#include <stdio.h>
#include <stdlib.h>


/**
 * @brief Creates and adds a new pellet to the scenepp
 *
 * Generates a pellet at a random location within the game boundaries
 * and adds it to the provided scenepp.
 */
void new_pellet_handler(scenepp_t *scenepp);

#endif // #ifndef __HANDLER_H__