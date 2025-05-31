#include <stdlib.h>

#include "body.h"
#include "color.h"
#include "config.h"
#include "custom_forces.h"
#include "forces.h"
#include "list.h"
#include "player.h"
#include "scenepp.h"
#include "util.h"

player_t *player_init(size_t player_ID, color_t player_color) {
  player_t *player = malloc(sizeof(player_t));
  player->planet_list =
      list_init(INITIAL_LIST_CAPACITY,
                NULL); // planet_list does not own the bodies to which it
                       // points, and thus should not free them

  player->player_color = player_color;

  player->player_ID = player_ID;

  vector_t *player_direction = malloc(sizeof(vector_t));
  *player_direction = VEC_ZERO;
  player->player_direction = player_direction;

  return player;
}

void player_spawn(scenepp_t *scenepp, player_t *player) {
  // make the circular shape
  // (the list_t of vector are centered around {0,0}, but once they're put
  // into a body we will use body_set_centroid to move the whole body around);
  double radius = mass_to_radius(INITIAL_PLAYER_MASS);
  list_t *circle_shape = make_circle(VEC_ZERO, radius);

  // make the info
  body_info_t base_info = {.type = PLANET, .radius = radius};
  // printf("void player_spawn: base_info init complete\n");
  planet_info_t *planet_info = malloc(sizeof(planet_info_t));
  planet_info->base = base_info;
  planet_info->player_ID = player->player_ID;
  planet_info->recombination_timer = INITIAL_RECOMBINATION_TIMER;
  // printf("void player_spawn: planet_info init complete\n");

  // make the body and set it to a random location
  body_t *planet = body_init_with_info(circle_shape, INITIAL_PLAYER_MASS,
                                       player->player_color, planet_info, free);
  vector_t planet_pos = {rand_double(MIN.x + radius, MAX.x - radius),
                         rand_double(MIN.y + radius, MAX.y - radius)};
  body_set_centroid(planet, planet_pos);
  body_set_velocity(planet, VEC_ZERO);

  // add it to the scene (which automatically adds it to the right player)
  scenepp_add_body(scenepp, planet);

  create_thrust(scenepp, player->player_direction, planet);
  create_modified_drag(scenepp, planet);
  create_wall_repulsion(scenepp, planet);
  // TODO: add intraplayer repulsion force creator
}

void player_free(player_t *player) {
  free(player->player_direction);
  list_free(player->planet_list);
  free(player);
}