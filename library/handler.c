#include <stdio.h>
#include <stdlib.h>

#include "body.h"
#include "config.h"
#include "custom_forces.h"
#include "handler.h"
#include "list.h"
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
void planet_set_mass(scenepp_t *scenepp, body_t *planet, double new_mass) {
  body_info_t *info = (body_info_t *)body_get_info(planet);
  if (info->type != PLANET) {
    printf("ERROR: planet_set_mass in handler.c recevied incorrect body of "
           "type %d\n",
           info->type);
  }
  planet_info_t *planet_info = (planet_info_t *)info;

  // create copy of the inputted planet, except with the new mass
  planet_spawn(scenepp, new_mass, planet_info->player_ID,
               planet_info->recombination_timer, body_get_color(planet),
               body_get_centroid(planet), body_get_velocity(planet));

  // delete the old one
  scenepp_remove_body(scenepp, planet);
}

/**
 * Determines if a planet has been fully consumed
 *
 * @param body1 the body_t representing the planet
 * @param body2 the body_t representing the planet
 * @return returns body that is not consumed returns NULL if nothing is consumed
 */
void consumer(scenepp_t *scenepp, body_t *consumer, body_t *consumed) {
  double consumer_mass = body_get_mass(consumer);
  double consumed_mass = body_get_mass(consumed);
  vector_t consumer_centroid = body_get_centroid(consumer);
  vector_t consumed_centroid = body_get_centroid(consumed);
  vector_t diff = vec_subtract(consumer_centroid, consumed_centroid);
  double diff_len = vec_get_length(diff);
  double consumer_radius = ((body_info_t *)body_get_info(consumer))->radius;
  double consumed_radius = ((body_info_t *)body_get_info(consumed))->radius;

  if (diff_len < (consumer_radius - consumed_radius)) {
    printf("PELLET DETECTED\n");
    planet_set_mass(scenepp, consumer, consumer_mass + consumed_mass);
    scenepp_remove_body(scenepp, consumed);
  }
}

void eat_handler(scenepp_t *scenepp, body_t *planet, body_t *pellet) {
  if (!body_is_removed(planet) && !body_is_removed(pellet)) {
    consumer(scenepp, planet, pellet);
  }
}

typedef struct planet_update {
  size_t player_ID;
  size_t planet_list_index;
  bool remove;
  double additional_mass;
}

void covering_detection(scenepp_t *scenepp) {

  

  // TODO: change to while loop (num_bodies changes)
  size_t k = 0; // scene body index (TODO: change to collision region index)
  while (k < scenepp_bodies(scenepp)) {
    // must get planet pointer again because planet_set_mass deletes the old one
    body_t *planet00 = (body_t *)list_get(
        planet_list0, 0); // TODO: index might have to be adjusted if other
                          // planets are getting removed from the planet list
    body_t *body = scenepp_get_body(scenepp, k);
    body_info_t *body_info = (body_info_t *)body_get_info(body);
    // TODO: move cover detection to here instead of consumer?
    if (body_info->type == PELLET) {
      eat_handler(scenepp, planet00, body);
    }
    // TODO: Devour Detection
    k++;
  }

  // loop over every player
  for(size_t i = 0; i < list_size(scenepp->player_list); i++){
    list_t *player_list = scenepp->player_list;
    player_t *player = (player_t *)list_get(player_list, i);
    list_t *planet_list = player->planet_list;

    
    // recombine and virus affects j
      // recombine reduces removes a planet from the planet_list, which could either be before or after the current planet in index
      // virus adds a few planets to the end of the planet_list
    // eat and devour and virus affect k
      // eat reduces the number of bodies in the scene by 1
      // devour reduces the number of bodies 
    
    // loop over every planet
    for (size_t j = 0; j < list_size(planet_list); j++){
  
      // loop over every other body in the scene (TODO: change to collision region)
      size_t k = 0; // scene body index (TODO: change to collision region index)
      while (k < scenepp_bodies(scenepp)) {
        // regarding the following line:
            // must get planet pointer inside the inner most loop because planet_set_mass deletes the old one
            // TODO: fix once there's recombining
            // (whether to increment j will depend on whether the recombined planet was before or after this
            // planet in the planet_list)
        body_t *planet = (body_t *)list_get(planet_list, j);    
        body_t *body = scenepp_get_body(scenepp, k);
        body_info_t *body_info = (body_info_t *)body_get_info(body);
        // TODO: move cover detection to here instead of consumer?
        if (body_info->type == PELLET) {
          eat_handler(scenepp, planet00, body);
        }
        else if(devour) {

        }
        else{
          k++;
        }
        // TODO: Devour Detection
        
      }
    }
  }
}