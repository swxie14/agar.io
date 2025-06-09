#include <stdio.h>
#include <stdlib.h>

#include "asset.h"
#include "asset_cache.h"
#include "body.h"
#include "config.h"
#include "custom_forces.h"
#include "forces.h"
#include "handler.h"
#include "list.h"
#include "math.h"
#include "player.h"
#include "scenepp.h"
#include "sdl_wrapper.h"
#include "state.h"
#include "string.h"
#include "util.h"
#include "vector.h"

/*
handler.c function list:
public functions:
  on_key
  new_pellet_handler
  new_virus_handler
  user_key_updater
  cover_detector
  player_respawn_if_needed
  bot_action_generator
  update_leaderboard

private functions:
  planet_update_mass
  planet_eject
  split_handler
  eject_handler
  consume
  infect
  cover_handler
  compare_players
*/

// to be called on any key press
void on_key(char key, key_event_type_t type, double held_time, state_t *state) {
  if ((size_t)key < NUM_MOVEMENT_KEYS) {
    (state->key_register)[(size_t)key] = (type == KEY_PRESSED);
  }

  if ((size_t)key >= NUM_MOVEMENT_KEYS && (size_t)key < NUM_KEYS) {
    (state->key_register)[(size_t)key] = (type == KEY_RELEASED);
  }
}

void new_pellet_handler(scenepp_t *scenepp) {
  // make circle of correct radius
  double radius = mass_to_radius(PELLET_MASS);
  list_t *circle_shape = make_circle(VEC_ZERO, radius);

  // make appropriate info and color for the pellet
  body_info_t *info = malloc(sizeof(body_info_t));
  info->type = PELLET;
  info->radius = radius;
  color_t color = color_get_random();

  // create the pellet body and set it to a random location
  body_t *pellet =
      body_init_with_info(circle_shape, PELLET_MASS, color, info, free);

  vector_t pellet_pos = {rand_double(MIN.x + radius, MAX.x - radius),
                         rand_double(MIN.y + radius, MAX.y - radius)};
  body_set_centroid(pellet, pellet_pos);

  // add to scenepp
  scenepp_add_body(scenepp, pellet);
}

void new_virus_handler(scenepp_t *scenepp) {
  // make circle of correct radius
  double radius = mass_to_radius(VIRUS_MASS);
  vector_t virus_pos = {rand_double(MIN.x + radius, MAX.x - radius),
                        rand_double(MIN.y + radius, MAX.y - radius)};

  list_t *circle_shape = make_circle(virus_pos, radius);

  // make appropriate info and color for the virus
  body_info_t *info = malloc(sizeof(body_info_t));
  info->type = VIRUS;
  info->radius = radius;
  color_t color = {.red = 0, .green = 1, .blue = 0};

  // create the virus body and set it to a random location
  body_t *virus =
      body_init_with_info(circle_shape, VIRUS_MASS, color, info, free);

  // add to scenepp
  scenepp_add_body(scenepp, virus);

  // remove any food inside the body of the virus
  size_t num_bodies = scenepp_bodies(scenepp);

  for (size_t i = 0; i < num_bodies; i++) {
    body_t *body = scenepp_get_body(scenepp, i);
    body_info_t *body_info = (body_info_t *)body_get_info(body);
    if (body_info->type == PELLET) {
      vector_t pellet_centroid = body_get_centroid(body);
      vector_t diff = vec_subtract(pellet_centroid, virus_pos);
      double dist = vec_get_length(diff);
      if (dist < radius)
        scenepp_remove_body(scenepp, body);
    }
  }
}

/**
 * @brief As long as the planet is not marked for removal, updates the planet's
 * mass and radius according to the planet's info's mass_to_add field by
 * deleting the old planet and making a new one.
 *
 * Since the shape of a body cannot be editted, this function spawns a new
 * planet with the exact same parameters as the original one and adds it to the
 * scenepp (which therefore positions the new one at the end of the scene,
 * and player_list). This function then calls scenepp_remove_body on the
 * original one. Note that the body doesn't get removed from the scene or freed
 * until scenepp_tick (this is the reason why there are so many !body_is_removed
 * checks all throughout this project).
 *
 * @param planet the body_t representing the planet
 * @param new_mass the new mass to set for the planet
 * @return a pointer to the updated planet body_t
 */
void planet_update_mass(scenepp_t *scenepp, body_t *planet) {
  if (!body_is_removed(planet)) {
    body_info_t *info = (body_info_t *)body_get_info(planet);
    if (info->type != PLANET) {
      printf(
          "ERROR: planet_update_mass in handler.c recevied incorrect body of "
          "type %d\n",
          info->type);
      return;
    }

    planet_info_t *planet_info = (planet_info_t *)info;
    double new_mass = body_get_mass(planet) + planet_info->mass_to_add;

    // mark the old one for removal. The removal must happen before the creation
    // of the new one, otherwise there will incorrectly be a recombination force
    // between the old and the new
    scenepp_remove_body(scenepp, planet);

    // create copy of the inputted planet, except with the new mass
    planet_spawn(scenepp, new_mass, planet_info->player_ID,
                 planet_info->recombination_timer, 0, body_get_color(planet),
                 body_get_centroid(planet), body_get_velocity(planet));
  }
}

/**
 * Creates a new planet with the provided mass, placed on the edge of the
 * original planet and with a velocity specified by the provided unit direction
 * vector. No change is made by this function to the original planet's mass. 
 * planet_eject is not to be confused with the eject ability (which ejects a
 * pellet).
 */
void planet_eject(scenepp_t *scenepp, body_t *planet, double new_mass,
                  vector_t direction) {
  vector_t centroid = body_get_centroid(planet);
  vector_t split_velocity = vec_multiply(SPLIT_SPEED, direction);
  planet_info_t *planet_info = (planet_info_t *)body_get_info(planet);
  color_t planet_color = body_get_color(planet);

  // offset new centroid to avoid initial overlap
  double centroid_offset = planet_info->base.radius + mass_to_radius(new_mass);
  vector_t new_centroid =
      vec_add(centroid, vec_multiply(centroid_offset, direction));
  planet_spawn(scenepp, new_mass, planet_info->player_ID,
               INITIAL_RECOMBINATION_TIMER, 0, planet_color, new_centroid,
               split_velocity);
}

/**
 * Causes every sufficient big planet of the provided player to split, shooting
 * out a new planet with half the original mass in the direction of the original
 * planet's velocity, and then halves the original planets' masses.
 */
void split_handler(scenepp_t *scenepp, player_t *player) {
  size_t player_ID = player->player_ID;
  size_t num_init_bodies = scenepp_bodies(scenepp);

  // loop through bodies in scene and identify planets of the player, calling
  // body_eject, which spawns a new planet
  for (size_t i = 0; i < num_init_bodies; i++) {
    body_t *body = scenepp_get_body(scenepp, i);
    body_info_t *body_info = (body_info_t *)body_get_info(body);

    double mass = body_get_mass(body);
    if (mass >= MIN_SPLIT_MASS && body_info->type == PLANET &&
        (((planet_info_t *)body_info)->player_ID) == player_ID) {
      vector_t planet_vel = body_get_velocity(body);
      double planet_len = vec_get_length(planet_vel);
      vector_t planet_dir = vec_multiply(1 / planet_len, planet_vel);

      double new_mass = body_get_mass(body) / 2;
      planet_eject(scenepp, body, new_mass, planet_dir);
    }
  }

  // update mass of all planets in player to be half the original mass
  for (size_t i = 0; i < num_init_bodies; i++) {
    body_t *body = scenepp_get_body(scenepp, i);
    body_info_t *body_info = (body_info_t *)body_get_info(body);

    double mass = body_get_mass(body);
    if (mass >= MIN_SPLIT_MASS && body_info->type == PLANET) {
      planet_info_t *planet_info = (planet_info_t *)body_info;
      if (planet_info->player_ID == player_ID) {
        planet_info->mass_to_add = -body_get_mass(body) / 2;
        planet_info->recombination_timer = INITIAL_RECOMBINATION_TIMER;
        planet_update_mass(scenepp, body); // also marks old body for removal
      }
    }
  }
}

/**
 * For each of the player's sufficiently large planets, creates a new pellet
 * with with a velocity matching the planet's direction of travel. The planets
 * which eject a pellet also have their masses reduced. eject_handler is not to
 * be confused with the planet_eject (which ejects a planet).
 */
void eject_handler(scenepp_t *scenepp, player_t *player) {
  size_t num_bodies = scenepp_bodies(scenepp);
  size_t player_ID = player->player_ID;

  // must loop over scenepp, not planet list, because planet_update_mass
  // changes the index of planets within the player's planet list
  for (size_t i = 0; i < num_bodies; i++) {

    // check if ejecting is appropriate and possible
    body_t *planet = scenepp_get_body(scenepp, i);
    double planet_mass = body_get_mass(planet);
    body_info_t *planet_info = (body_info_t *)body_get_info(planet);
    if (!body_is_removed(planet) && planet_info->type == PLANET &&
        ((planet_info_t *)planet_info)->player_ID == player_ID &&
        planet_mass > MIN_EJECT_MASS) {

      // make pellet to be ejected
      double radius = mass_to_radius(EJECT_MASS);
      list_t *circle_shape = make_circle(VEC_ZERO, radius);

      // make appropriate info and color for the pellet
      body_info_t *info = malloc(sizeof(body_info_t));
      info->type = PELLET;
      info->radius = radius;
      body_t *pellet = body_init_with_info(circle_shape, EJECT_MASS,
                                           player->player_color, info, free);

      // assign pellet's position and velocity
      vector_t velocity = body_get_velocity(planet);
      double speed = vec_get_length(velocity);
      vector_t unit_velocity;
      if (speed == 0) {
        unit_velocity = DEFAULT_EJECT_DIR;
      } else {
        unit_velocity = vec_multiply(1 / speed, velocity);
      }

      vector_t eject_velocity = vec_multiply(EJECT_VELOCITY, unit_velocity);
      body_set_velocity(pellet, eject_velocity);

      vector_t planet_centroid = body_get_centroid(planet);
      vector_t eject_direction = vec_multiply(
          ((body_info_t *)body_get_info(planet))->radius, unit_velocity);
      vector_t eject_disp = vec_add(planet_centroid, eject_direction);
      body_set_centroid(pellet, eject_disp);

      // add
      scenepp_add_body(scenepp, pellet);
      create_drag(scenepp->scene, EJECT_DRAG_CONSTANT, pellet);

      // remove mass from original body
      ((planet_info_t *)body_get_info(planet))->mass_to_add = -EJECT_MASS;
      planet_update_mass(scenepp, planet);
    }
  }
}

void user_key_updater(state_t *state) {
  // calculate user0 direction
  vector_t user0_direction = VEC_ZERO;
  if ((state->key_register)[W]) {
    user0_direction = vec_add(user0_direction, UNIT_VEC_UP);
  }
  if ((state->key_register)[A]) {
    user0_direction = vec_add(user0_direction, UNIT_VEC_LEFT);
  }
  if ((state->key_register)[S]) {
    user0_direction = vec_add(user0_direction, UNIT_VEC_DOWN);
  }
  if ((state->key_register)[D]) {
    user0_direction = vec_add(user0_direction, UNIT_VEC_RIGHT);
  }
  double len_0 = vec_get_length(user0_direction);
  if (len_0 > 1) {
    user0_direction = vec_multiply(1 / len_0, user0_direction);
  }
  // save user0 direction
  list_t *player_list = state->scenepp->player_list;
  player_t *player0 = list_get(player_list, 0);
  *(player0->player_direction) = user0_direction;

  // calculate user1 direction
  vector_t user1_direction = VEC_ZERO;
  if ((state->key_register)[UP_ARROW]) {
    user1_direction = vec_add(user1_direction, UNIT_VEC_UP);
  }
  if ((state->key_register)[LEFT_ARROW]) {
    user1_direction = vec_add(user1_direction, UNIT_VEC_LEFT);
  }
  if ((state->key_register)[DOWN_ARROW]) {
    user1_direction = vec_add(user1_direction, UNIT_VEC_DOWN);
  }
  if ((state->key_register)[RIGHT_ARROW]) {
    user1_direction = vec_add(user1_direction, UNIT_VEC_RIGHT);
  }
  double len_1 = vec_get_length(user1_direction);
  if (len_1 > 1) {
    user1_direction = vec_multiply(1 / len_1, user1_direction);
  }
  // save user1 direction
  player_t *player1 = list_get(player_list, 1);
  *(player1->player_direction) = user1_direction;

  // call key activated abilities upon the release of that key
  // split
  if ((state->key_register)[SPACE_BAR]) {
    split_handler(state->scenepp, player0);
    (state->key_register)[SPACE_BAR] = false;
  }

  if ((state->key_register)[RIGHT_SHIFT]) {
    split_handler(state->scenepp, player1);
    (state->key_register)[RIGHT_SHIFT] = false;
  }

  // eject
  if ((state->key_register)[E]) {
    eject_handler(state->scenepp, player0);
    (state->key_register)[E] = false;
  }

  if ((state->key_register)[RETURN]) {
    eject_handler(state->scenepp, player1);
    (state->key_register)[RETURN] = false;
  }
}

/**
 * Increases the consumer's mass_to_add by an amount equal to the consumed's
 * mass. Calls scenepp_remove_body on the consumed. This function should not be
 * used unless !body_is_removed(consumer) && !body_is_removed(consumed)
 */
void consume(scenepp_t *scenepp, body_t *consumer, body_t *consumed) {
  double consumed_mass = body_get_mass(consumed);
  planet_info_t *consumer_info = (planet_info_t *)body_get_info(consumer);
  consumer_info->mass_to_add += consumed_mass;
  scenepp_remove_body(scenepp, consumed);
}

/**
 * To be called when a virus is consumed. Removes consumer and creates 8 new
 * planets shooting out in 8 directions, each with 1/8 the original mass.
 */
void infect(scenepp_t *scenepp, body_t *consumer) {
  double mass = body_get_mass(consumer);

  double len = vec_get_length((vector_t){.x = 1, .y = 1});

  vector_t directions[] = {
      UNIT_VEC_UP,
      UNIT_VEC_DOWN,
      UNIT_VEC_LEFT,
      UNIT_VEC_RIGHT,
      vec_multiply(1 / len, vec_add(UNIT_VEC_UP, UNIT_VEC_LEFT)),
      vec_multiply(1 / len, vec_add(UNIT_VEC_UP, UNIT_VEC_RIGHT)),
      vec_multiply(1 / len, vec_add(UNIT_VEC_DOWN, UNIT_VEC_LEFT)),
      vec_multiply(1 / len, vec_add(UNIT_VEC_DOWN, UNIT_VEC_RIGHT))};
  size_t num_directions = sizeof(directions) / sizeof(directions[0]);
  for (size_t i = 0; i < num_directions; i++) {
    planet_eject(scenepp, consumer, mass / num_directions, directions[i]);
  }
  scenepp_remove_body(scenepp, consumer);
}

/**
 * A switch statement wrapper that calls the appropriate handler function based
 * on the type/player of the consumed body.
 *
 * Note that the handler functions called by this function will mark the
 * consumed as removed and will add to the consumer's info's mass_to_add, but
 * will not actually call planet_update_mass. It is the responsibility of
 * cover_detector to actually call planet_update_mass on body_i once it has
 * finished looping through all the body_j.
 */
void cover_handler(scenepp_t *scenepp, body_t *consumer, body_t *consumed,
                   body_info_t *consumed_info) {
  switch (consumed_info->type) {
  case PELLET: {
    // eat
    consume(scenepp, consumer, consumed);
    break;
  }
  case PLANET: {
    planet_info_t *consumer_planet_info =
        (planet_info_t *)body_get_info(consumer);
    planet_info_t *consumed_planet_info = (planet_info_t *)consumed_info;
    if (consumer_planet_info->player_ID == consumed_planet_info->player_ID) {
      // recombine (only if both are ready)
      if (consumer_planet_info->recombination_timer == 0 &&
          consumed_planet_info->recombination_timer == 0) {
        consume(scenepp, consumer, consumed);
      }
    } else {
      // devour
      consume(scenepp, consumer, consumed);
    }
    break;
  }
  case VIRUS: {
    // virus
    consume(scenepp, consumer, consumed);
    infect(scenepp, consumer);
    break;
  }
  }
}

void cover_detector(scenepp_t *scenepp) {
  // loop through all bodies in the scene and consider them as candidates for
  // being able to cover another body.

  for (size_t i = 0; i < scenepp_bodies(scenepp); i++) {
    body_t *body_i = scenepp_get_body(scenepp, i);
    body_info_t *body_i_info = (body_info_t *)body_get_info(body_i);
    if (body_i_info->type == PLANET) {
      double radius_i = body_i_info->radius;
      planet_info_t *planet_i_info = (planet_info_t *)body_i_info;

      // now, loop through all bodies in the scene and consider them as
      // candidates for being covered by body_i
      for (size_t j = 0; j < scenepp_bodies(scenepp); j++) {
        body_t *body_j = scenepp_get_body(scenepp, j);
        // must check body_i again because the virus handler (infect) might
        // be executed, marking body_i for removal
        if (!body_is_removed(body_i) && !body_is_removed(body_j) &&
            body_i != body_j) {
          body_info_t *body_j_info = (body_info_t *)body_get_info(body_j);

          // now, compute whether body i coveres body j using their radii
          double radius_j = body_j_info->radius;
          double radius_diff = (radius_i - radius_j);
          vector_t s = vec_subtract(body_get_centroid(body_i),
                                    body_get_centroid(body_j));
          double dist_squared = s.x * s.x + s.y * s.y;
          if (radius_diff > 0 && dist_squared < radius_diff * radius_diff) {
            cover_handler(scenepp, body_i, body_j, body_j_info);
          }
        }
      }

      // create new body and enact mass changes only if mass change is
      // nonzero.
      if (!body_is_removed(body_i) &&
          planet_i_info->mass_to_add > PELLET_MASS / 2) {
        planet_update_mass(scenepp, body_i);
      }
    }
  }
}

void player_respawn_if_needed(scenepp_t *scenepp) {
  list_t *player_list = scenepp->player_list;
  for (size_t i = 0; i < list_size(player_list); i++) {
    player_t *player = list_get(player_list, i);
    if (list_size(player->planet_list) == 0) {
      player_spawn(scenepp, player);
    }
  }
}

void bot_action_generator(scenepp_t *scenepp) {
  list_t *player_list = scenepp->player_list;
  for (size_t i = NUM_USERS; i < NUM_PLAYERS; i++) {
    player_t *bot = list_get(player_list, i);

    // If the target of the bot is marked for removal, make sure to not point
    // to it any further. Otherwise, accessing bot->target after it's freed by
    // scenepp_tick will cause a heap-use-after-free error.
    // Since this is the only way to prevent the above issue, there must be
    // no further body removals between bot_action_generator and scenepp_tick.
    if (bot->target != NULL && body_is_removed(bot->target)) {
      bot->target = NULL;
    }

    // If the bot has no planets, it cannot do anything
    if (list_size(bot->planet_list) == 0) {
      continue;
    }

    body_t *bot_planet = list_get(bot->planet_list, 0);
    double bot_mass = body_get_mass(bot_planet);
    if (bot->target == NULL) {
      size_t num_players = list_size(scenepp->player_list);
      player_t *target_player = NULL;
      if (num_players != 0) {
        body_t *target_planet = NULL;

        // Dumb bots target random players
        if (bot->player_type == DUMB_BOT) {
          size_t target_index = rand() % num_players;
          target_player = list_get(scenepp->player_list, target_index);
          // Target that player if their first planet is smaller than the bot's
          if (list_size(target_player->planet_list) > 0) {
            target_planet = list_get((target_player)->planet_list, 0);
          }
        }
        // Smart bots target the closest player
        else {
          target_planet = scenepp_get_closest_player_body(
              scenepp, bot_planet, bot_mass * TARGET_MASS_THRESHOLD);
        }
        if (target_planet != NULL && body_get_mass(target_planet) < bot_mass &&
            !body_is_removed(target_planet)) {
          // Smart bots will only target planets if they are nearby
          if (bot->player_type == SMART_BOT) {
            vector_t target_pos = body_get_centroid(target_planet);
            vector_t bot_pos = body_get_centroid(bot_planet);
            double distance = vec_get_length(vec_subtract(target_pos, bot_pos));
            if (distance < SMART_BOT_TARGET_DISTANCE) {
              bot->target = target_planet;
            }
          } else { // Dumb bots will target any planet
            bot->target = target_planet;
          }
        }
      }
    }

    // If the above didn't produce a valid target, then:
    if (bot->target == NULL) {
      // If the target is too big or no nearby players, go to a nearby pellet
      // instead

      // Dumb bots eat random pellets
      body_t *pellet = NULL;
      if (bot->player_ID == DUMB_BOT) {
        pellet = scenepp_get_pellet(scenepp, bot_planet, false);
      } else { // Smart bots eat the closest pellets
        pellet = scenepp_get_pellet(scenepp, bot_planet, true);
      }

      if (pellet != NULL && !body_is_removed(pellet)) {
        bot->target = pellet;
      } else {
        // If no pellet is found, just set target to user
        player_t *user = list_get(player_list, rand() % NUM_USERS);
        // If the user has planets and planet 0 is not removed, target
        // planet 0.
        if (list_size(user->planet_list) > 0) {
          body_t *planet0 = list_get(user->planet_list, 0);
          if (!body_is_removed(planet0)) {
            bot->target = planet0;
          }
        }
      }
    }

    // If all three potential targets (target_planet, pellet, user's planet0)
    // are somehow all simultaneously marked for removal on the same frame,
    // then just leave the target as NULL.

    // Move towards the target (if it exists)
    if (bot->target != NULL) {
      vector_t target_pos = body_get_centroid(bot->target);
      vector_t bot_pos = body_get_centroid(bot_planet);
      vector_t direction = vec_subtract(target_pos, bot_pos);
      double len = vec_get_length(direction);
      if (len > 0) {
        direction = vec_multiply(1 / len, direction); // Normalize the direction
      }
      *(bot->player_direction) = direction; // Set new direction
    }

    // If the bot is smart, it has the ability to split
    // to catch up to the target if the target is nearby
    if (bot->player_type == SMART_BOT && bot->target != NULL) {
      // If the target is within a certain distance and mass, split
      vector_t target_pos = body_get_centroid(bot->target);
      vector_t bot_pos = body_get_centroid(bot_planet);
      vector_t direction = vec_subtract(target_pos, bot_pos);
      double len = vec_get_length(direction);
      double target_mass =
          body_get_mass(bot->target); // Get the mass of the target
      double bot_mass =
          body_get_mass(bot_planet); // Get the mass of the bot's planet
      size_t num_bot_planets =
          list_size(bot->planet_list); // Get the number of planets the bot has
      if (len < SMART_BOT_SPLIT_DISTANCE && target_mass < bot_mass / 2 &&
          target_mass > EJECT_MASS && // Ensure the target is not just a pellet
          bot_mass > MIN_EJECT_MASS &&
          num_bot_planets < 4 // Bots should only split twice
      ) {
        // If the target is within the split distance and mass, split
        split_handler(scenepp, bot);
      }
    }
  }
}

/**
 * Compare players based on their total mass.
 * a and b are pointers to player_t *
 * This function is used for sorting players in descending order of mass (in
 * update_leaderboard)
 */
int compare_players(const void *a, const void *b) {
  player_t *player_a = *(player_t **)a;
  player_t *player_b = *(player_t **)b;
  size_t mass_a = player_get_mass(player_a);
  size_t mass_b = player_get_mass(player_b);
  return (mass_b > mass_a) - (mass_a > mass_b);
}

void update_leaderboard(SDL_Rect **leaderboard_rect, scenepp_t *scenepp) {
  size_t size = list_size(scenepp->player_list);
  player_t *players[size];
  // Sort players by mass
  for (size_t i = 0; i < size; i++) {
    players[i] = list_get(scenepp->player_list, i);
  }
  qsort(players, size, sizeof(player_t *), compare_players);

  // Form leaderboard message
  size_t leaderboard_size =
      size < LEADERBOARD_MAX_PLAYERS ? size : LEADERBOARD_MAX_PLAYERS;
  for (size_t i = 0; i < leaderboard_size; i++) {
    SDL_Rect *rect = leaderboard_rect[i];
    player_t *player = players[i];
    size_t mass = player_get_mass(player);
    size_t max_text_len = LEADERBOARD_MAX_TEXT_LENGTH;
    char *player_text = malloc(max_text_len * sizeof(char));
    char *player_type;
    switch (player->player_type) {
    case USER:
      player_type = "User";
      break;
    case DUMB_BOT:
      player_type = "Dumb Bot";
      break;
    case SMART_BOT:
      player_type = "Smart Bot";
      break;
    default:
      player_type = "Player";
      break;
    }
    snprintf(player_text, max_text_len, "%zu. %s %zu: %zu", i + 1, player_type,
             player->player_ID, mass);

    asset_show_text(LEADERBOARD_FONT_PATH, *rect, player_text,
                    LEADERBOARD_FONT_COLOR);
    free(player_text);
  }

  sdl_show();
  return;
}