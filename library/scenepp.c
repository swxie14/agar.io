#include <stdio.h>
#include <stdlib.h>

#include "body.h"
#include "config.h"
#include "list.h"
#include "player.h"
#include "scene.h"
#include "scenepp.h"

// Copied over from scenepp.h on May 27 (so check if it's out of date)
// typedef struct scenepp {
//   scene_t *scene;      // Internally stores and owns all bodies in the game.
//                        // scene_free will free them all at the end
//   list_t *player_list; // a list of player_t; number of players doesn't
//   change
//                        // throughout the game
//   list_t *collision_list; // some sort of way to store which region of the
//                           // screen each body is in Each element of this list
//                           is
//                           // a list of body_t Make into a 2D array?
// } scenepp_t;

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
  body_info_t *info = (body_info_t *)body_get_info(body);
  if (info->type == PLANET) {
    size_t player_idx = ((planet_info_t *)info)->player_ID;
    player_t *player = (player_t *)list_get(scenepp->player_list, player_idx);
    list_add(player->planet_list, body);
  }
  scene_add_body(scenepp->scene, body);
}

void scenepp_remove_body(scenepp_t *scenepp, body_t *body) {

  // if a planet, additional scenepp operations need to be done
  body_info_t *info = (body_info_t *)body_get_info(body);
  body_type_t type = info->type;
  if (info->type == PLANET) {
    printf("STILL HERE?\n");
  }
  if (info->type == PELLET) {
    printf("YES BOY?\n");
  }
  // First, regardless of type, label for removal from scene
  body_remove(body);

  if (type == PLANET) {
    // remove pointer from appropriate player's planet_list
    size_t player_idx = ((planet_info_t *)info)->player_ID;
    player_t *player = (player_t *)list_get(scenepp->player_list, player_idx);
    size_t num_planets = list_size(player->planet_list);

    for (size_t i = 0; i < num_planets; i++) {
      body_t *player_body = (body_t *)list_get(player->planet_list, i);
      if (player_body == body) {
        list_remove(player->planet_list, i);
        break;
      }
    }
  }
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