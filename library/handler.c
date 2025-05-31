#include <stdio.h>
#include <stdlib.h>

#include "body.h"
#include "config.h"
#include "handler.h"
#include "math.h"
#include "player.h"
#include "scenepp.h"
#include "util.h"
#include "vector.h"

// to be called on any key press
void on_key(char key, key_event_type_t type, double held_time, state_t *state) {
  if ((size_t)key < NUM_MOVEMENT_KEYS) {
    (state->movement_key_register)[(size_t)key] = (type == KEY_PRESSED);
  }

  // TODO, call appropriate handler functions for other keys
}

// Generate a single pellet at a random location and adds it to the scenepp.
void new_pellet_handler(scenepp_t *scenepp) {
  // make circle of correct radius
  double radius = mass_to_radius(PELLET_MASS);
  list_t *circle_shape = make_circle(VEC_ZERO, radius);

  // make appropriate info and color for the pellet
  body_info_t *info = malloc(sizeof(body_info_t));
  info->type = PELLET;
  info->radius = radius;
  double red = rand_double(0, 1);
  double green = rand_double(0, 1);
  double blue = rand_double(0, 1);
  color_t color = {.red = red, .green = green, .blue = blue};

  // create the pellet body and set it to a random location
  body_t *pellet =
      body_init_with_info(circle_shape, PELLET_MASS, color, info, free);

  vector_t pellet_pos = {rand_double(MIN.x + radius, MAX.x - radius),
                         rand_double(MIN.y + radius, MAX.y - radius)};
  body_set_centroid(pellet, pellet_pos);

  // add to scenep
  scenepp_add_body(scenepp, pellet);
}

void user_movement_updater(state_t *state) {
  // calculate user0 direction
  vector_t user0_direction = VEC_ZERO;
  if ((state->movement_key_register)[W]) {
    user0_direction = vec_add(user0_direction, UNIT_VEC_UP);
  }
  if ((state->movement_key_register)[A]) {
    user0_direction = vec_add(user0_direction, UNIT_VEC_LEFT);
  }
  if ((state->movement_key_register)[S]) {
    user0_direction = vec_add(user0_direction, UNIT_VEC_DOWN);
  }
  if ((state->movement_key_register)[D]) {
    user0_direction = vec_add(user0_direction, UNIT_VEC_RIGHT);
  }
  double len_0 = vec_get_length(user0_direction);
  if (len_0 > 1) {
    user0_direction = vec_multiply(1 / len_0, user0_direction);
  }

  // calculate user1 direction
  vector_t user1_direction = VEC_ZERO;
  if ((state->movement_key_register)[UP_ARROW]) {
    user1_direction = vec_add(user1_direction, UNIT_VEC_UP);
  }
  if ((state->movement_key_register)[LEFT_ARROW]) {
    user1_direction = vec_add(user1_direction, UNIT_VEC_LEFT);
  }
  if ((state->movement_key_register)[DOWN_ARROW]) {
    user1_direction = vec_add(user1_direction, UNIT_VEC_DOWN);
  }
  if ((state->movement_key_register)[RIGHT_ARROW]) {
    user1_direction = vec_add(user1_direction, UNIT_VEC_RIGHT);
  }
  double len_1 = vec_get_length(user1_direction);
  if (len_1 > 1) {
    user1_direction = vec_multiply(1 / len_1, user1_direction);
  }

  // save user0 direction
  list_t *player_list = state->scenepp->player_list;
  player_t *player0 = list_get(player_list, 0);
  *(player0->player_direction) = user0_direction;

  // save user1 direction
  player_t *player1 = list_get(player_list, 1);
  *(player1->player_direction) = user1_direction;
}

/**
 * Sets the mass of a planet.
 *
 * @param planet the body_t representing the planet
 * @param new_mass the new mass to set for the planet
 * @return a pointer to the updated planet body_t
 */
// void planet_set_mass(body_t *planet, double new_mass) {
//   body_info_t *info = (body_info_t *)body_get_info(planet);
//   if (info->type == PLANET) {
//     planet_info_t *planet_info = (planet_info_t *)info;

//     // Update radius and info
//     double radius = mass_to_radius(new_mass);
//     planet_info->base.radius = radius;

//     // Update mass
//     body_set_mass(planet, new_mass);

//     // Update shape (e.g., circle)
//     list_t *new_shape = make_circle(body_get_centroid(planet), radius);
//     list_t *old_shape = body_get_shape(planet);
//     body_set_shape(planet, new_shape);
//     list_free(old_shape);
//   }
//}

/**
 * Determines if a planet has been fully consumed
 *
 * @param body1 the body_t representing the planet
 * @param body2 the new mass to set for the planet
 * @return returns body that is not consumed returns NULL if nothing is consumed
 */
// void consumer(scenepp_t *scenepp, body_t *body1, body_t *body2) {
//   double body1_mass = body_get_mass(body1);
//   double body2_mass = body_get_mass(body2);
//   vector_t body1_centroid = body_get_centroid(body1);
//   vector_t body2_centroid = body_get_centroid(body2);
//   vector_t diff = vec_subtract(body1_centroid, body2_centroid);
//   double diff_len = vec_get_length(diff);
//   double body1_radius = mass_to_radius(body1_mass);
//   double body2_radius = mass_to_radius(body2_mass);

//   if (diff_len < (body1_radius - body2_radius)) {
//     body_t *consumed = body1_radius < body2_radius ? body1 : body2;
//     body_t *consumer = body1_radius > body2_radius ? body1 : body2;
//     planet_set_mass(consumer, body1_mass + body2_mass);
//     scenepp_remove_body(scenepp, consumed);
//   }
// }

// void eat_handler(scenepp_t *scenepp, body_t *planet, body_t *pellet) {
//   consumer(scenepp, planet, pellet);
// }
