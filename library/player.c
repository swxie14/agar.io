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

player_t *player_init(size_t player_ID, color_t player_color,
                      player_type_t player_type) {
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
  player->player_type = player_type;
  player->target = NULL; // no target to begin with

  return player;
}

void player_spawn(scenepp_t *scenepp, player_t *player) {
  double radius = mass_to_radius(INITIAL_PLAYER_MASS);
  vector_t planet_pos = {rand_double(MIN.x + radius, MAX.x - radius),
                         rand_double(MIN.y + radius, MAX.y - radius)};
  planet_spawn(scenepp, INITIAL_PLAYER_MASS, player->player_ID,
               INITIAL_RECOMBINATION_TIMER, 0, player->player_color, planet_pos,
               VEC_ZERO);
}

size_t player_get_mass(player_t *player) {
  size_t total_mass = 0;
  for (size_t i = 0; i < list_size(player->planet_list); i++) {
    body_t *planet = list_get(player->planet_list, i);
    if (!body_is_removed(planet)) {
      total_mass += body_get_mass(planet);
    }
  }
  return total_mass;
}

void player_free(player_t *player) {
  free(player->player_direction);
  list_free(player->planet_list);
  free(player);
}