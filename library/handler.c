#include <stdio.h>
#include <stdlib.h>

#include "asset.h"
#include "asset_cache.h"
#include "body.h"
#include "config.h"
#include "custom_forces.h"
#include "handler.h"
#include "list.h"
#include "math.h"
#include "player.h"
#include "scenepp.h"
#include "state.h"
#include "string.h"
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
  // save user0 direction
  list_t *player_list = state->scenepp->player_list;
  player_t *player0 = list_get(player_list, 0);
  *(player0->player_direction) = user0_direction;

  // calculate user1 direction
  if (NUM_USERS == 2) {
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
    // save user1 direction
    player_t *player1 = list_get(player_list, 1);
    *(player1->player_direction) = user1_direction;
  }
}

/**
 * @brief Updates the planet's mass and radius according to the planet's info's
 * mass_to_add field.
 *
 * Since the shape of a body cannot be editted, this function spawns a new
 * planet with the exact same parameters as the original one and adds it to the
 * scenepp (which therefore positions the new one at the end of the scene,
 * player_list, and collision region list). This function then calls
 * scenepp_remove_body on the original one. Note that the body doesn't get
 * removed from the scene until scenepp_tick.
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

    // create copy of the inputted planet, except with the new mass
    planet_spawn(scenepp, new_mass, planet_info->player_ID,
                 planet_info->recombination_timer, 0, body_get_color(planet),
                 body_get_centroid(planet), body_get_velocity(planet));

    // mark the old one for removal
    scenepp_remove_body(scenepp, planet);
  }
}

/**
 * Increases the consumer's mass_to_add by an amount equal to the consumed's
 * mass. Calls scenepp_remove_body on the consumed.
 */
void consume(scenepp_t *scenepp, body_t *consumer, body_t *consumed) {
  if (!body_is_removed(consumer) && !body_is_removed(consumed)) {
    double consumed_mass = body_get_mass(consumed);
    planet_info_t *consumer_info = (planet_info_t *)body_get_info(consumer);
    consumer_info->mass_to_add += consumed_mass;
    scenepp_remove_body(scenepp, consumed);
  }
}

/**
 * A switch statement wrapper that calls the appropriate handler function based
 * on the type/player of the consumed body.
 *
 * Note that the handler functions called by this function will mark the
 * consumed as removed and will add to the consumer's info's mass_to_add but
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
      // recombine
    } else {
      // devour
      consume(scenepp, consumer, consumed);
    }
    break;
  }
  case VIRUS: {
    // virus
    // consume(scenepp, consumer, consumed);
    // TODO: add splits
    break;
  }
  }
}

/**
 * TODO: when implementing collision list, move the actual removal of body
 * pointers from planet_list and collison region list out from
 * scenepp_remove_body and into scenepp_tick. This way, the whole cover
 * detection function can iterate through the collision region list without
 * having to worry about indicies.
 */
void cover_detector(scenepp_t *scenepp) {
  // loop through all bodies in the scene and consider them as candidates for
  // being able to cover another body.

  for (size_t i = 0; i < scenepp_bodies(scenepp); i++) {
    body_t *body_i = scenepp_get_body(scenepp, i);
    if (!body_is_removed(body_i)) {
      body_info_t *body_i_info = (body_info_t *)body_get_info(body_i);
      if (body_i_info->type == PLANET) {
        double radius_i = body_i_info->radius;
        planet_info_t *planet_i_info = (planet_info_t *)body_i_info;

        // now, loop through all bodies in the scene and consider them as
        // candidates for being covered by body_i
        for (size_t j = 0; j < scenepp_bodies(scenepp); j++) {
          body_t *body_j = scenepp_get_body(scenepp, j);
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
        if (planet_i_info->mass_to_add > PELLET_MASS / 2) {
          planet_update_mass(scenepp, body_i);
        }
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
    if (list_size(bot->planet_list) == 0) {
      // If the bot has no planets, it cannot do anything
      continue;
    }
    body_t *bot_planet = list_get(bot->planet_list, 0);
    if (bot->player_type == DUMB_BOT) {
      if (bot->target == NULL || body_is_removed(bot->target)) {
        list_t *nearby_players =
            scenepp_get_nearby_players(scenepp, bot_planet);
        size_t num_players = list_size(nearby_players);
        if (num_players != 0) {
          // Pick a random player to target
          size_t target_index = rand() % num_players;
          player_t *target_player = list_get(nearby_players, target_index);
          // Target that player if their first planet is smaller than the bot's
          if (list_size(target_player->planet_list) > 0) {
            body_t *target_planet = list_get((target_player)->planet_list, 0);
            if (body_get_mass(target_planet) < body_get_mass(bot_planet)) {
              bot->target = target_planet;
            }
          }
        }
      }
      if (bot->target == NULL || body_is_removed(bot->target)) {
        // If the target is too big or no nearby players, go to a nearby pellet
        // instead
        body_t *pellet = scenepp_get_nearby_pellet(scenepp, bot_planet);
        if (pellet != NULL) {
          bot->target = pellet;
        } else {
          // If no pellet is found, just set target to user
          player_t *user = list_get(player_list, rand() % NUM_USERS);
          // If the user has planets, target their first planet
          if (list_size(user->planet_list) > 0 &&
              !body_is_removed(list_get(user->planet_list, 0))) {
            bot->target = list_get(user->planet_list, 0);
          } else {
            // If the user has no planets, don't move
            bot->target = bot_planet;
          }
        }
      }
      // Move towards the target
      vector_t target_pos = body_get_centroid(bot->target);
      vector_t bot_pos = body_get_centroid(bot_planet);
      vector_t direction = vec_subtract(target_pos, bot_pos);
      double len = vec_get_length(direction);
      if (len > 0) {
        direction = vec_multiply(1 / len, direction); // Normalize the direction
      }
      *(bot->player_direction) = direction; // Set new direction
    }
  }
}

int compare_players(const void *a, const void *b) {
  // Compare players based on their total mass
  // a and b are pointers to player_t*
  // This function is used for sorting players in descending order of mass (in
  // update_leaderboard)
  player_t *player_a = *(player_t **)a;
  player_t *player_b = *(player_t **)b;
  size_t mass_a = player_get_mass(player_a);
  size_t mass_b = player_get_mass(player_b);
  return (mass_b > mass_a) - (mass_a > mass_b);
}

void update_leaderboard(SDL_Rect **leaderboard_rect, TTF_Font *font,
                        scenepp_t *scenepp) {
  size_t size = list_size(scenepp->player_list);
  player_t *players[size];
  // Sort players by mass
  for (size_t i = 0; i < size; i++) {
    players[i] = list_get(scenepp->player_list, i);
  }
  qsort(players, size, sizeof(player_t *), compare_players);

  // Render leaderboard background
  SDL_Texture *leaderboard_texture =
      (SDL_Texture *)asset_cache_obj_get_or_create(ASSET_IMAGE,
                                                   LEADERBOARD_IMG_PATH);
  SDL_Rect *leaderboard_rect_full = leaderboard_rect[0];
  sdl_render_image(leaderboard_texture, leaderboard_rect_full);

  // Form leaderboard message
  size_t leaderboard_size =
      size < LEADERBOARD_MAX_PLAYERS ? size : LEADERBOARD_MAX_PLAYERS;
  for (size_t i = 0; i < leaderboard_size; i++) {
    SDL_Rect *rect = leaderboard_rect[i + 1];
    player_t *player = players[i];
    size_t mass = player_get_mass(player);
    char *player_text =
        malloc(50 * sizeof(char)); // 50 characters should be enough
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
    snprintf(player_text, 50, "%zu. %s %zu: %zu", i + 1, player_type,
             player->player_ID, mass);
    SDL_Texture *message = sdl_get_text_texture(
        font, player_text, (SDL_Color){255, 255, 255, 255});
    sdl_render_text(message, rect);
    free(player_text);
    SDL_DestroyTexture(message);
  }

  sdl_show();
  return;
}