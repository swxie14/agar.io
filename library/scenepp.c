#include <stdio.h>
#include <stdlib.h>

#include "asset.h"
#include "body.h"
#include "config.h"
#include "list.h"
#include "player.h"
#include "scene.h"
#include "scenepp.h"

scenepp_t *scenepp_init() {
  scenepp_t *scenepp = malloc(sizeof(scenepp_t));
  scenepp->scene = scene_init();
  scenepp->player_list =
      list_init(INITIAL_LIST_CAPACITY, (free_func_t)player_free);

  // Generate the two users, each with their own color
  player_t *player0 = player_init(0, PLAYER_0_COLOR, USER);
  list_add(scenepp->player_list, player0);
  player_t *player1 = player_init(1, PLAYER_1_COLOR, USER);
  list_add(scenepp->player_list, player1);

  // Generate the bots
  for (size_t i = NUM_USERS; i < NUM_PLAYERS; i++) {
    player_type_t bot_type = DUMB_BOT;
    if (i >= NUM_USERS + NUM_DUMB_BOTS) {
      bot_type = SMART_BOT; // The last few players are smart bots
    }
    player_t *player = player_init(i, color_get_random(), bot_type);
    list_add(scenepp->player_list, player);
  }

  return scenepp;
}

size_t scenepp_bodies(scenepp_t *scenepp) {
  // pure wrapper
  return scene_bodies(scenepp->scene);
}

body_t *scenepp_get_body(scenepp_t *scenepp, size_t index) {
  // pure wrapper
  return scene_get_body(scenepp->scene, index);
}

void scenepp_add_body(scenepp_t *scenepp, body_t *body) {
  scene_add_body(scenepp->scene, body);
  body_info_t *info = (body_info_t *)body_get_info(body);
  if (info->type == PLANET) {
    size_t player_idx = ((planet_info_t *)info)->player_ID;
    player_t *player = (player_t *)list_get(scenepp->player_list, player_idx);
    list_add(player->planet_list, body);
  }

  body_info_t *body_info = body_get_info(body);
  if (body_info->type == PLANET) {
    planet_info_t *planet_info = (planet_info_t *)body_info;
    size_t player_ID = planet_info->player_ID;
    if (player_ID == 0) {
      asset_make_image_with_body(PLAYER0_PATH, body);
    } else if (player_ID == 1) {
      asset_make_image_with_body(PLAYER1_PATH, body);
    } else if (player_ID > 1) {
      asset_make_image_with_body(BOT_PATH, body);
    }
  } else if (body_info->type == PELLET) {
    asset_make_image_with_body(STAR_PATH, body);
  } else if (body_info->type == VIRUS) {
    asset_make_image_with_body(VIRUS_PATH, body);
  }
}

void scenepp_remove_body(scenepp_t *scenepp, body_t *body) {
  // First, regardless of type, label for removal from scene
  body_remove(body);

  // if a planet, search through player's planet_list to remove
  body_info_t *info = (body_info_t *)body_get_info(body);
  body_type_t type = info->type;
  if (type == PLANET) {
    size_t player_ID = ((planet_info_t *)info)->player_ID;
    player_t *player = (player_t *)list_get(scenepp->player_list, player_ID);
    list_t *planet_list = player->planet_list;
    size_t num_planets = list_size(planet_list);
    bool found_planet = false;
    size_t i = 0;
    while (!found_planet && i < num_planets) {
      body_t *player_body = (body_t *)list_get(player->planet_list, i);
      if (player_body == body) {
        list_remove(planet_list, i);
        found_planet = true; // we can assume that the body will only ever be
                             // pointed to by one element of the planet_list
      }
      i++;
    }
    if (!found_planet) {
      printf("ERROR: scenepp_remove_body could not find planet within player "
             "%zu's planet list\n",
             player_ID);
    }
  }

  asset_remove_body(body);
  // TODO: remove body from collision region list, regardless of body's type
}

body_t *scenepp_get_closest_player_body(scenepp_t *scenepp, body_t *body,
                                        double mass_threshold) {
  double closest_distance = __DBL_MAX__;
  body_t *closest_player = NULL;
  size_t num_players = list_size(scenepp->player_list);
  vector_t body_centroid = body_get_centroid(body);
  for (size_t i = 0; i < num_players; i++) {
    player_t *player = (player_t *)list_get(scenepp->player_list, i);
    if (list_size(player->planet_list) == 0) {
      continue; // skip players with no planets
    }
    body_t *player_planet = list_get(player->planet_list, 0);
    if (player_planet != NULL && !body_is_removed(player_planet) &&
        body_get_mass(player_planet) < mass_threshold) {
      vector_t player_centroid = body_get_centroid(player_planet);
      double distance =
          vec_get_length(vec_subtract(body_centroid, player_centroid));
      if (distance < closest_distance) {
        closest_distance = distance;
        closest_player = player_planet;
      }
    }
  }
  return closest_player;
}

body_t *scenepp_get_pellet(scenepp_t *scenepp, body_t *body, bool closest) {
  // For now, just return a random pellet from the scenepp
  size_t num_bodies = scenepp_bodies(scenepp);
  list_t *pellet_list = list_init(INITIAL_LIST_CAPACITY, NULL);
  double closest_distance = __DBL_MAX__;
  body_t *closest_pellet = NULL;
  for (size_t i = 0; i < num_bodies; i++) {
    body_t *candidate = scenepp_get_body(scenepp, i);
    body_info_t *info = (body_info_t *)body_get_info(candidate);
    if (info->type == PELLET && !body_is_removed(candidate)) {
      if (closest) {
        // If closest flag set, check if this pellet is the closest
        double distance = vec_get_length(vec_subtract(
            body_get_centroid(candidate), body_get_centroid(body)));
        if (distance < closest_distance) {
          closest_distance = distance;
          closest_pellet = candidate;
        }
      } else {
        // If not closest, just add to the list for random selection
        list_add(pellet_list, candidate);
      }
    }
  }

  size_t num_pellets = list_size(pellet_list);
  body_t *pellet = NULL;
  if (closest) {
    pellet = closest_pellet;
  } else if (num_pellets > 0) {
    pellet = list_get(pellet_list, rand() % num_pellets);
  }
  list_free(pellet_list);
  return pellet;
}

void scenepp_add_force_creator(scenepp_t *scenepp,
                               force_creator_t force_creator, void *aux,
                               list_t *bodies, free_func_t freer) {
  // pure wrapper
  scene_add_force_creator(scenepp->scene, force_creator, aux, bodies, freer);
}

void scenepp_tick(scenepp_t *scenepp, double dt) {
  scene_tick(scenepp->scene, dt);

  // decrement the recombination_timer of each planet
  for (size_t i = 0; i < NUM_PLAYERS; i++) {
    player_t *player = list_get(scenepp->player_list, i);
    list_t *planets = player->planet_list;
    size_t num_planets = list_size(planets);
    for (size_t j = 0; j < num_planets; j++) {
      body_t *planet = list_get(planets, j);
      planet_info_t *planet_info = (planet_info_t *)body_get_info(planet);
      planet_info->recombination_timer -= dt;
      if (planet_info->recombination_timer < 0) {
        planet_info->recombination_timer = 0;
      }
    }
  }
}

void scenepp_free(scenepp_t *scenepp) {
  // pure wrapper
  list_free(scenepp->player_list);
  scene_free(scenepp->scene);
  free(scenepp);
}