#include <stdio.h>
#include <stdlib.h>

#include "config.h"
#include "math.h"
#include "scenepp.h"
#include "sdl_wrapper.h"
#include "vector.h"

/** 
 * Helper to make a list of vectors for a circle shape.
 */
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

/**
 * Helper to return a random double between `low` and `high`.
 */
double rand_double(double low, double high) {
  return (high - low) * rand() / RAND_MAX + low;
}

/** 
 * The definition of how mass should be converted to radius for all bodies
 * in this game. Whenever a body is spawned or its mass changes, this function
 * is needed to calculate its new radius. Result is scaled by the RADIUS_SCALE
 * constant.
 */
double mass_to_radius(double mass) { return RADIUS_SCALE * sqrt(mass); }

// Generate a single pellet at a random location and adds it to the scenepp.
void new_pellet_handler(scenepp_t *scenepp) {
  // make circle of correct radius
  list_t *circle_shape = make_circle((vector_t){0, 0}, PELLET_RADIUS);

  // make appropriate info and color for the pellet
  body_info_t *info = malloc(sizeof(body_info_t));
  info->type = PELLET;
  info->radius = PELLET_RADIUS;
  double red = rand_double(0, 1);
  double green = rand_double(0, 1);
  double blue = rand_double(0, 1);
  color_t color = {.red = red, .green = green, .blue = blue};

  // create the pellet body and set it to a random location
  body_t *pellet =
      body_init_with_info(circle_shape, PELLET_MASS, color, info, free);

  vector_t pellet_pos = {
      rand_double(MIN.x + PELLET_RADIUS, MAX.x - PELLET_RADIUS),
      rand_double(MIN.y + PELLET_RADIUS, MAX.y - PELLET_RADIUS)};
  body_set_centroid(pellet, pellet_pos);

  // add to scenep
  scenepp_add_body(scenepp, pellet);
}

/**
 * Sets the mass of a planet.
 *
 * @param planet the body_t representing the planet
 * @param new_mass the new mass to set for the planet
 * @return a pointer to the updated planet body_t
 */
// void planet_set_mass(body_t *planet, double new_mass) {
//   body_info_t *info = (body_info_t *)body_get_info(planet);
//   if (info->type == PLANET) {
//     planet_info_t *planet_info = (planet_info_t *)info;
//     double radius = mass_to_radius(new_mass);
//     planet_info->base.radius = radius;
//     list_t *shape = make_circle(body_get_centroid(planet), radius);
//     body_t *new_planet = body_init_with_info(
//         shape, new_mass, body_get_color(planet), info, free);
//     *planet = *new_planet;
//     body_free(new_planet);
//   }
// }

// // to be called on any key press
// void on_key(char key, key_event_type_t type, double held_time, state_t
// *state) {
//   state->movement_key_register
//   if (key < NUM_MOVEMENT_KEYS) {
//     state->movement_key_register[key] = type==KEY_PRESSED;
//   }
//   // TODO, call appropriate handler functions for other keys
// }