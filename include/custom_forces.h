#ifndef CUSTOM_FORCES_H
#define CUSTOM_FORCES_H

#include "body.h"
#include "config.h"
#include "scenepp.h"
#include "vector.h"

/**
 * Attaches a thrust force creator to the provided `body` which, during every
 * scenepp_tick, accelerates the body in the direction of the unit vector
 * pointed to by `direction`. The constant accleration is achieved by scaling
 * force with mass.
 *
 * @param scenepp the scenepp in which the body and force creators live
 * @param direction a unit vector indicating the direction of thrust. This
 * does not own this vector and will not free it
 * @param body the body to which thrust should be applied every scenepp_tick
 */
void create_thrust(scenepp_t *scenepp, vector_t *direction, body_t *body);

/**
 * @brief creates a drag force which opposes the velocity of the body
 *
 * This drag is intended to be used in combination with the constant
 * acceleration created by `create_thrust` to achieve a terminal velocity. The
 * drag force magnitude is scaled with the body's mass such that more massive
 * bodies achieve lower terminal velocities (as is the case in agario). The
 * relationship is logarithmic, meaning every 10x increase in mass causes an
 * equal decrease in terminal velocity.
 */
void create_modified_drag(scenepp_t *scenepp, body_t *body);

/**
 * @brief creates a repulsion between the provided body and the boundaries of
 * the scene.
 *
 * The repulsion begins when any part of the circular body exits the rectangle
 * defined by MIN and MAX. Calculations are based on the body's radius and the
 * WALL_REPULSION_SCALE and the resultant repulsive accelration is independent
 * of the body's mass. The further inside the wall, the larger the repulsion
 * magnitude.
 */
void create_wall_repulsion(scenepp_t *scenepp, body_t *body);

/**
 * @brief Depending on the recombination timers of the two bodies (belonging to
 * the same player), applies either a slight attractive or strong repulsive
 * force.
 *
 * - If the max of the two recombination timers is above 0, there's a slight
 * attractive force if the bodies don't overlap but a strong repulsive force
 * if they do.
 * - If both recombination timers are 0, there's a slight attractive force to
 * encourage recombination.
 */
void create_recombination_force(scenepp_t *scenepp, body_t *body1,
                                body_t *body2);

#endif // CUSTOM_FORCES_H