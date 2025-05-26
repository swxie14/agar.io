#ifndef __HANDLER_H__
#define __HANDLER_H__

#include "state.h"
#include "scene.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Handles timer-based events in the game system
 * 
 * Processes time-dependent events including the generation of pellets
 * and viruses at appropriate intervals.
 *
 * @param scenepp Pointer to the scene++ object managing game elements
 * @param time Pointer to the elapsed time value to track intervals
 */
void timer_event_detector(scenepp_t *scenepp, double *time);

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
body_t *make_circle(vector_t center, double radius, double mass,
                    color_t color);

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