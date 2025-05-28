#include <stdlib.h>

#include "body.h"
#include "color.h"
#include "config.h"
#include "handler.h"
#include "list.h"
#include "player.h"
#include "scenepp.h"
#include "util.h"

player_t *player_init(size_t player_ID, color_t player_color) {
  player_t *player = malloc(sizeof(player_t));
  player->planet_list = list_init(INITIAL_LIST_CAPACITY, NULL);
  player->player_color = player_color;
  player->player_ID = player_ID;
  return player;
}

// TODO: remove `position` input and change to spawn at random location
// TODO: calculate initial player radius based on INITAL_PLAYER_MASS rather
//       than hardcoding it.
void player_spawn(scenepp_t *scenepp, player_t *player, vector_t position) {
  // make the circular shape
  // (the list_t of vector are centered around {0,0}, but once they're put
  // into a body we will use body_set_centroid to move the whole body around);
  list_t *circle_shape = make_circle((vector_t){0, 0}, INITIAL_PLAYER_RADIUS);

  // make the info
  body_info_t base_info = {.type = PLANET, .radius = INITIAL_PLAYER_RADIUS};
  // printf("void player_spawn: base_info init complete\n");
  planet_info_t *planet_info = malloc(sizeof(planet_info_t));
  planet_info->base = base_info;
  planet_info->player_ID = player->player_ID;
  planet_info->recombination_timer = INITIAL_RECOMBINATION_TIMER;
  // printf("void player_spawn: planet_info init complete\n");

  // make the body
  body_t *planet = body_init_with_info(circle_shape, INITIAL_PLAYER_MASS,
                                       player->player_color, planet_info, free);
  body_set_centroid(planet, position);
  body_set_velocity(planet, VEC_ZERO);

  // add it to the scene (which automatically adds it to the right player)
  scenepp_add_body(scenepp, planet);
}

void player_free(player_t *player) {
  list_free(player->planet_list);
  free(player);
}