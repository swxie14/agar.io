#include <stdio.h>
#include <stdlib.h>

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

  // Generate the NUM_PLAYERS number of players
  for (size_t i = 0; i < NUM_PLAYERS; i++) {
    player_t *player = player_init(i, PLAYER_COLORS[i]);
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
}

void scenepp_remove_body(scenepp_t *scenepp, body_t *body) {
  printf("scenepp_remove_body: body_is_removed: %d\n", body_is_removed(body));
  // First, regardless of type, label for removal from scene
  body_info_t *info = (body_info_t *)body_get_info(body);
  body_type_t type = info->type;

  // DEBUG
  size_t num_planets = 0;
  for (size_t i = 0; i < scenepp_bodies(scenepp); i++) {
    if (((body_info_t *)body_get_info(scenepp_get_body(scenepp, i)))->type ==
        PLANET) {
      num_planets++;
    }
  }
  printf("scenepp_remove_body: There are %zu planets\n", num_planets);

  printf("scenepp_remove_body: Body Type %d\n", type);
  if (type == PLANET) {
    planet_info_t *planet_info = (planet_info_t *)body_get_info(body);
    printf("scenepp_remove_body: Planet of player %zu being removed\n",
           planet_info->player_ID);
  }
  // END DEBUG

  body_remove(body);

  // if a planet, search through player's planet_list to remove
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

  // TODO: remove body from collision region list, regardless of body's type
}

void scenepp_add_force_creator(scenepp_t *scenepp,
                               force_creator_t force_creator, void *aux,
                               list_t *bodies, free_func_t freer) {
  // pure wrapper
  scene_add_force_creator(scenepp->scene, force_creator, aux, bodies, freer);
}

void scenepp_tick(scenepp_t *scenepp, double dt) {
  scene_tick(scenepp->scene, dt);
}

void scenepp_free(scenepp_t *scenepp) {
  // pure wrapper
  scene_free(scenepp->scene);
  free(scenepp);
}