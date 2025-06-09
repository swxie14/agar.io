#include <assert.h>

#include "body.h"
#include "config.h"
#include "custom_forces.h"
#include "forces.h"
#include "math.h"
#include "player.h" //TODO: remove
#include "scenepp.h"
#include "stdio.h"
#include "vector.h"

// Creates a thrust in the direction pointed to by aux to achieve the same
// acceleration for all mass. To be asssinged by create_wall_repulsion to
// bodies in the scene
void thrust_creator(void *aux, list_t *bodies) {
  vector_t *direction = (vector_t *)aux;
  body_t *body = (body_t *)list_get(bodies, 0);
  double mass = body_get_mass(body);

  vector_t thrust_force = vec_multiply(PLAYER_ACCELERATION * mass, *direction);
  body_add_force(body, thrust_force);
}

void create_thrust(scenepp_t *scenepp, vector_t *direction, body_t *body) {
  list_t *bodies = list_init(1, NULL); // Create a list to hold the body
  list_add(bodies, body);              // Add the body to the list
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

// to be asssinged by create_wall_repulsion to bodies in the scene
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
  body_add_force(body, repulsive_force);
}

void create_wall_repulsion(scenepp_t *scenepp, body_t *body) {
  list_t *bodies = list_init(1, NULL); // Create a list to hold the body
  list_add(bodies, body);              // Add the body to the list
  scenepp_add_force_creator(scenepp, wall_repulsion_creator, NULL, bodies,
                            NULL);
}

// to be asssinged by create_recombination_force to bodies in the scene
// asserts both bodies are planets
void recombination_force_creator(void *aux, list_t *bodies) {
  body_t *planet1 = list_get(bodies, 0);
  body_t *planet2 = list_get(bodies, 1);

  // get planet1's information
  body_info_t *planet1_body_info = body_get_info(planet1);
  assert(planet1_body_info->type == PLANET);
  planet_info_t *planet1_info = (planet_info_t *)planet1_body_info;
  double timer1 = planet1_info->recombination_timer;

  // get planet2's information
  body_info_t *planet2_body_info = body_get_info(planet2);
  assert(planet2_body_info->type == PLANET);
  planet_info_t *planet2_info = (planet_info_t *)planet2_body_info;
  double timer2 = planet2_info->recombination_timer;

  // see how much the planets overlap
  // (overlap > 0 means overlap. overlap < 0 means they don't)
  vector_t s =
      vec_subtract(body_get_centroid(planet2), body_get_centroid(planet1));
  double distance = vec_get_length(s);
  double r_sum = planet1_body_info->radius + planet2_body_info->radius;
  double overlap = r_sum - distance;
  vector_t u12 =
      vec_multiply(1 / distance, s); // calculate unit vector from body1 to
                                     // body2, which relies on body1 != body2

  // decide on acceleration magnitude and direction
  double attraction_accel;
  if (overlap < 0) {
    // if no overlap, apply attractive force regarless of recombination timer
    attraction_accel = RECOMBINATION_ATTRACTION; // constant accel
  } else {
    // if overlap, make force depending on the max recombination timer
    double max_timer = timer1 > timer2 ? timer1 : timer2;
    if (max_timer > 0) {
      // repel if not yet ready to recombine (negative attraction)
      attraction_accel = -RECOMBINATION_REPULSION * overlap;
    } else {
      // attract if ready to recombine
      attraction_accel = RECOMBINATION_ATTRACTION; // constant accel
      
    }
  }

  // apply final force
  vector_t f1 = vec_multiply(body_get_mass(planet1) * attraction_accel, u12);
  vector_t f2 = vec_multiply(-body_get_mass(planet2) * attraction_accel, u12);

  // DEBUG
  // find player id and planet index
  // player_t *player =
  //     list_get(((scenepp_t *)aux)->player_list, planet1_info->player_ID);
  // list_t *planets = player->planet_list;
  // size_t planet1_index = 99;
  // size_t planet2_index = 99;
  // for (size_t i = 0; i < list_size(planets); i++) {
  //   if (list_get(planets, i) == planet1) {
  //     planet1_index = i;
  //   }
  //   if (list_get(planets, i) == planet2) {
  //     planet2_index = i;
  //   }
  // }
  // printf("planet1_index: %zu\n", planet1_index);
  // printf("planet2_index: %zu\n", planet2_index);
  // printf("radius1: %f\n", planet1_body_info->radius);
  // printf("radius2: %f\n", planet2_body_info->radius);
  // printf("attraction_accel: %f\n", attraction_accel);
  // printf("c1: {%f, %f}\n", body_get_centroid(planet1).x,
  //        body_get_centroid(planet1).y);
  // printf("c2: {%f, %f}\n", body_get_centroid(planet2).x,
  //        body_get_centroid(planet2).y);
  // printf("s: {%f, %f}\n", s.x, s.y);
  // printf("f1: {%f, %f}\n", f1.x, f1.y);
  // printf("\n");

  body_add_force(planet1, f1);
  body_add_force(planet2, f2);
}

void create_recombination_force(scenepp_t *scenepp, body_t *body1,
                                body_t *body2) {
  list_t *bodies = list_init(2, NULL); // Create a list to hold the body
  list_add(bodies, body1);             // Add the bodies to the list
  list_add(bodies, body2);
  scenepp_add_force_creator(scenepp, recombination_force_creator, scenepp,
                            bodies, // todo: change aux back to void
                            NULL);
}