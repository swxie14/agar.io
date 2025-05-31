#include "custom_forces.h"
#include "body.h"
#include "config.h"
#include "forces.h"
#include "math.h"
#include "scenepp.h"
#include "stdio.h"
#include "vector.h"

// Creates a thrust in the direction pointed to by aux to achieve the same
// acceleration for all mass.
void thrust_creator(void *aux, list_t *bodies) {
  vector_t *direction = (vector_t *)aux;
  body_t *body = (body_t *)list_get(bodies, 0);
  double mass = body_get_mass(body);

  vector_t thrust_force = vec_multiply(PLAYER_ACCELERATION * mass, *direction);
  // vector_t velocity = body_get_velocity(body);
  // printf("Thrust Force %f, %f ;", thrust_force.x, thrust_force.y);
  // printf("Velocity: %f, %f ; ", velocity.x, velocity.y);

  body_add_force(body, thrust_force);
}

void create_thrust(scenepp_t *scenepp, vector_t *direction, body_t *body) {
  list_t *bodies = list_init(1, NULL); // Create a list to hold the body
  list_add(bodies, body);              // Add the body to the list

  // Add the force creator to the scenepp
  printf("Adding thrust force creator\n");
  scenepp_add_force_creator(scenepp, thrust_creator, (void *)direction, bodies,
                            NULL);
}

void create_modified_drag(scenepp_t *scenepp, body_t *body) {
  double mass = body_get_mass(body);
  double terminal_velocity =
      (TERMINAL_VELOCITY_BASE -
       TERMINAL_VELOCITY_DROPOFF * log10(mass / INITIAL_PLAYER_MASS));
  double gamma = mass * PLAYER_ACCELERATION / terminal_velocity;
  create_drag(scenepp->scene, gamma, body);
}

void wall_repulsion_creator(void *aux, list_t *bodies) {
  // retrieve information
  body_t *body = (body_t *)list_get(bodies, 0);
  vector_t centroid = body_get_centroid(body);
  body_info_t *info = body_get_info(body);
  double radius = info->radius;

  // compute necessary acceleration
  vector_t a = VEC_ZERO;     // repulsion acceleration
  vector_t a_add = VEC_ZERO; // what needs to be added for each wall
  if (centroid.x - radius < MIN.x) {
    double distance_in = MIN.x - (centroid.x - radius);
    a_add = vec_multiply(WALL_REPULSION_SCALE * distance_in, UNIT_VEC_RIGHT);
    a = vec_add(a, a_add);
  }
  if (centroid.x + radius > MAX.x) {
    double distance_in = (centroid.x + radius) - MAX.x;
    a_add = vec_multiply(WALL_REPULSION_SCALE * distance_in, UNIT_VEC_LEFT);
    a = vec_add(a, a_add);
  }
  if (centroid.y - radius < MIN.y) {
    double distance_in = MIN.y - (centroid.y - radius);
    a_add = vec_multiply(WALL_REPULSION_SCALE * distance_in, UNIT_VEC_UP);
    a = vec_add(a, a_add);
  }
  if (centroid.y + radius > MAX.y) {
    double distance_in = (centroid.y + radius) - MAX.y;
    a_add = vec_multiply(WALL_REPULSION_SCALE * distance_in, UNIT_VEC_DOWN);
    a = vec_add(a, a_add);
  }

  // convert acceleration to force and apply
  double mass = body_get_mass(body);
  vector_t repulsive_force = vec_multiply(mass, a);

  // vector_t velocity = body_get_velocity(body);
  // printf("Thrust Force %f, %f ;", thrust_force.x, thrust_force.y);
  // printf("Velocity: %f, %f ; ", velocity.x, velocity.y);

  body_add_force(body, repulsive_force);
}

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
void create_wall_repulsion(scenepp_t *scenepp, body_t *body) {
  list_t *bodies = list_init(1, NULL); // Create a list to hold the body
  list_add(bodies, body);              // Add the body to the list

  // Add the force creator to the scenepp
  printf("Adding thrust force creator\n");
  scenepp_add_force_creator(scenepp, wall_repulsion_creator, NULL, bodies,
                            NULL);
}