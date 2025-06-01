#include <assert.h>
#include <math.h>
#include <stdlib.h>

#include "collision.h"
#include "body.h"



/**
 * Returns a list of vectors representing the edges of a shape.
 *
 * @param shape the list of vectors representing the vertices of a shape
 * @return a list of vectors representing the edges of the shape
 */
static list_t *get_edges(list_t *shape) {
  list_t *edges = list_init(list_size(shape), free);

  for (size_t i = 0; i < list_size(shape); i++) {
    vector_t *vec = malloc(sizeof(vector_t));
    assert(vec);
    *vec =
        vec_subtract(*(vector_t *)list_get(shape, i % list_size(shape)),
                     *(vector_t *)list_get(shape, (i + 1) % list_size(shape)));
    list_add(edges, vec);
  }

  return edges;
}

/**
 * Returns a vector containing the maximum and minimum length projections given
 * a unit axis and shape.
 *
 * @param shape the list of vectors representing the vertices of a shape
 * @param unit_axis the unit axis to project eeach vertex on
 * @return a vector in the form (max, min) where `max` is the maximum projection
 * length and `min` is the minimum projection length.
 */
static vector_t get_max_min_projections(list_t *shape, vector_t unit_axis) {
  double min = __DBL_MAX__;
  double max = -__DBL_MAX__;
  size_t vertices = list_size(shape);
  for (size_t i = 0; i < vertices; i++) {
    vector_t *vec = (vector_t *)list_get(shape, i);
    double proj = vec_dot(*vec, unit_axis);
    if (proj > max) {
      max = proj;
    }
    if (proj < min) {
      min = proj;
    }
  }
  return (vector_t){.x = max, .y = min};
}

/**
 * Determines whether two convex polygons intersect.
 * The polygons are given as lists of vertices in counterclockwise order.
 * There is an edge between each pair of consecutive vertices,
 * and one between the first vertex and the last vertex.
 *
 * @param shape1 the first shape
 * @param shape2 the second shape
 * @return whether the shapes are colliding
 */
static collision_info_t compare_collision(list_t *shape1, list_t *shape2,
                                          double *min_overlap) {
  list_t *edges1 = get_edges(shape1);
  collision_info_t info = {.collided = false};

  for (size_t i = 0; i < list_size(edges1); i++) {
    vector_t *edge = (vector_t *)list_get(edges1, i);
    vector_t perp = vec_rotate(*edge, M_PI / 2);
    double len = vec_get_length(perp);
    vector_t unit_perp = vec_multiply(1 / len, perp);
    vector_t proj_1 = get_max_min_projections(shape1, unit_perp);
    vector_t proj_2 = get_max_min_projections(shape2, unit_perp);

    if (proj_1.x < proj_2.y || proj_1.y > proj_2.x) {
      list_free(edges1);
      return info;
    }

    double overlap = fmin(proj_1.x, proj_2.x) - fmax(proj_1.y, proj_2.y);
    if (min_overlap != NULL && overlap < *min_overlap) {
      *min_overlap = overlap;
      info.axis = unit_perp;
    }
  }

  info.collided = true;
  list_free(edges1);
  return info;
}

collision_info_t find_collision(body_t *body1, body_t *body2) {
  list_t *shape1 = body_get_shape(body1);
  list_t *shape2 = body_get_shape(body2);

  double c1_overlap = __DBL_MAX__;
  double c2_overlap = __DBL_MAX__;

  collision_info_t collision1 = compare_collision(shape1, shape2, &c1_overlap);
  collision_info_t collision2 = compare_collision(shape2, shape1, &c2_overlap);

  list_free(shape1);
  list_free(shape2);

  if (!collision1.collided) {
    return collision1;
  }

  if (!collision2.collided) {
    return collision2;
  }

  if (c1_overlap < c2_overlap) {
    return collision1;
  }
  return collision2;
}
