#include <stdlib.h>

#include "config.h"
#include "custom_forces.h"
#include "math.h"
#include "player.h"
#include "util.h"

double rand_double(double low, double high) {
  return (high - low) * rand() / RAND_MAX + low;
}

double mass_to_radius(double mass) { return RADIUS_SCALE * sqrt(mass); }

list_t *make_circle(vector_t center, double radius) {
  list_t *c = list_init(CIRC_NPOINTS, free);

  for (size_t i = 0; i < CIRC_NPOINTS; i++) {
    double angle = 2 * M_PI * i / CIRC_NPOINTS;
    vector_t *v = malloc(sizeof(*v));
    vector_t unit = {cos(angle), sin(angle)};
    *v = vec_add(vec_multiply(radius, unit), center);
    list_add(c, v);
  }

  return c;
}

void planet_spawn(scenepp_t *scenepp, double mass, size_t player_ID,
                  double recombination_timer, double mass_to_add, color_t color,
                  vector_t pos, vector_t vel) {
  // make the circular shape
  // (the list_t of vector are centered around {0,0}, but once they're put
  // into a body we will use body_set_centroid to move the whole body around);
  double radius = mass_to_radius(mass);
  list_t *circle_shape = make_circle(VEC_ZERO, radius);

  // make the info
  body_info_t base_info = {.type = PLANET, .radius = radius};
  planet_info_t *planet_info = malloc(sizeof(planet_info_t));
  planet_info->base = base_info;
  planet_info->player_ID = player_ID;
  planet_info->recombination_timer = recombination_timer;
  planet_info->mass_to_add = mass_to_add;

  // make the body
  body_t *planet =
      body_init_with_info(circle_shape, mass, color, planet_info, free);
  body_set_centroid(planet, pos);
  body_set_velocity(planet, vel);

  // add it to the scene (which automatically adds it to the correct player)
  scenepp_add_body(scenepp, planet);

  // find player and add all necessary force creators
  player_t *player = list_get(scenepp->player_list, player_ID);
  create_thrust(scenepp, player->player_direction, planet);
  create_modified_drag(scenepp, planet);
  create_wall_repulsion(scenepp, planet);
  // recombination force creators between each pair of planets in the player
  list_t *planets = player->planet_list;
  size_t player_num_planets = list_size(planets);
  for (size_t i = 0; i < player_num_planets; i++) {
    body_t *planet_i = list_get(planets, i);
    if (!body_is_removed(planet_i) && planet_i != planet) {
      create_recombination_force(scenepp, planet, planet_i);
    }
  }
}
