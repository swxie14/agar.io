#include <stdlib.h>
#include <stdio.h>

#include "vector.h"
#include "math.h"
#include "scenepp.h"
#include "config.h"


/** Make a circle-shaped body object.
 *
 * @param center a vector representing the center of the body.
 * @param radius the radius of the circle
 * @param mass the mass of the body
 * @param color the color of the circle
 * @return pointer to the circle-shaped body
 */
body_t *make_circle(vector_t center, double radius, double mass,
                    color_t color) {
  list_t *c = list_init(CIRC_NPOINTS, free);

  for (size_t i = 0; i < CIRC_NPOINTS; i++) {
    double angle = 2 * M_PI * i / CIRC_NPOINTS;
    vector_t *v = malloc(sizeof(*v));
    vector_t unit = {cos(angle), sin(angle)};
    *v = vec_add(vec_multiply(radius, unit), center);
    list_add(c, v);
  }

  return body_init(c, mass, color);
}


// Generate a single pellet at a random location
void new_pellet_handler(scenepp_t *scenepp) {
    printf("CALL\n");
    vector_t pellet_pos = {
        rand() % (int)(MAX.x - 2 * PELLET_RADIUS) + PELLET_RADIUS,
        rand() % (int)(MAX.y - 2 * PELLET_RADIUS) + PELLET_RADIUS
        };
    printf("pellet pos generated\n");
    body_t *pellet =
        make_circle(pellet_pos, PELLET_RADIUS, PELLET_MASS, (color_t){1, 0, 0});
    printf("body generated\n");
    scenepp_add_body(scenepp, pellet);
}


// void split_handler(scenepp_t *scenepp, player_t *player){
//     return;
// }
