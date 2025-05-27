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
  player_t *player = player_init(0, PLAYER_1_COLOR);
  list_add(scenepp->player_list, player);

  return scenepp;
}

size_t scenepp_bodies(scenepp_t *scenepp) {
  return scene_bodies(scenepp->scene);
}

body_t *scenepp_get_body(scenepp_t *scenepp, size_t index) {
  return scene_get_body(scenepp->scene, index);
}

void scenepp_add_body(scenepp_t *scenepp, body_t *body) {
  body_info_t *info = (body_info_t *)body_get_info(body);
  if (info->type == PLANET) {
    size_t player_idx = ((planet_info_t *)info)->player_ID;
    player_t *player = list_get(scenepp->player_list, player_idx);
    list_add(player->planet_list, body);
  }
  scene_add_body(scenepp->scene, body);
}

void scenepp_remove_body(scenepp_t *scenepp, size_t index) {
  body_t *body = scene_get_body(scenepp->scene, index);
  body_info_t *info = (body_info_t *)body_get_info(body);

  if (info->type == PLANET) {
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

  scene_remove_body(scenepp->scene, index);
}

void scenepp_add_force_creator(scenepp_t *scenepp,
                               force_creator_t force_creator, void *aux,
                               list_t *bodies, free_func_t freer) {

  scene_add_force_creator(scenepp->scene, force_creator, aux, bodies, freer);
}

void scenepp_tick(scenepp_t *scenepp, double dt) {
  scene_tick(scenepp->scene, dt);
}

void scenepp_free(scenepp_t *scenepp) {
  scene_free(scenepp->scene);
  free(scenepp);
}