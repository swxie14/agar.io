#ifndef CONFIG_H
#define CONFIG_H
#include "vector.h"
#include <stddef.h>

extern const size_t CIRC_NPOINTS; // Number of points to draw circle
extern const vector_t MAX;        // Maximum vector for the scene
extern const size_t PELLET_RADIUS;
extern const double PELLET_MASS;

#endif // CONFIG_H