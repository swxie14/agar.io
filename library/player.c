#include <stdlib.h>

#include "body.h"
#include "color.h"
#include "config.h"
#include "handler.h"
#include "list.h"
#include "player.h"
#include "scenepp.h"

player_t *player_init(size_t player_ID, color_t player_color) {
  player_t *player = malloc(sizeof(player_t));
  player->planet_list = list_init(INITIAL_LIST_CAPACITY, NULL);
  player->player_color = player_color;
  player->player_ID = player_ID;
  return player;
}

void player_spawn(scenepp_t *scenepp, player_t *player, vector_t position) {
  list_t *circle_shape = make_circle(position, INITIAL_PLAYER_RADIUS);
  body_info_t *info = malloc(sizeof(body_info_t));
  info->type = PLANET;
  info->radius = INITIAL_PLAYER_RADIUS;
  body_t *player_body = body_init_with_info(circle_shape, INITIAL_PLAYER_MASS,
                                            player->player_color, info, free);
  body_set_velocity(player_body, VEC_ZERO);
  body_set_rotation(player_body, 0);
  scenepp_add_body(scenepp, player_body);
}

void player_free(player_t *player) {
  list_free(player->planet_list);
  free(player);
}