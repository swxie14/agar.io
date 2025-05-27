#include <stdio.h>
#include <stdlib.h>

#include "config.h"
#include "math.h"
#include "scenepp.h"
#include "sdl_wrapper.h"
#include "vector.h"

/** Helper to make a list of vectors for a circle shape.
 *
 * @param center a vector representing the center of the list.
 * @param radius the radius of the circle
 * @return pointer to the list of vectors representing the circle shape.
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
 * Helper to make a random double between @param low and @param high.
 */
double rand_double(double low, double high) {
  return (high - low) * rand() / RAND_MAX + low;
}

// Generate a single pellet at a random location
void new_pellet_handler(scenepp_t *scenepp) {
  vector_t pellet_pos = {
    rand_double(MIN.x + PELLET_RADIUS, MAX.x - PELLET_RADIUS),
    rand_double(MIN.y + PELLET_RADIUS, MAX.y - PELLET_RADIUS)};
  list_t *circle_shape = make_circle(pellet_pos, PELLET_RADIUS);

  body_info_t *info = malloc(sizeof(body_info_t));
  info->type = PELLET;
  info->radius = PELLET_RADIUS;
  double red = rand_double(0, 1);
  double green = rand_double(0, 1);
  double blue = rand_double(0, 1);
  color_t color = {.red = red, .green = green, .blue = blue};

  body_t *pellet =
      body_init_with_info(circle_shape, PELLET_MASS, color, info, free);
      
  scenepp_add_body(scenepp, pellet);
}

// void split_handler(scenepp_t *scenepp, player_t *player){
//     return;
// }

double mass_to_radius(double mass) { return RADIUS_SCALE * sqrt(mass); }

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