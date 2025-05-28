#include <stdlib.h>

#include "config.h"
#include "math.h"
#include "util.h"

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