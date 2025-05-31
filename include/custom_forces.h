#ifndef CUSTOM_FORCES_H
#define CUSTOM_FORCES_H


#include "vector.h"
#include "body.h"
#include "scenepp.h"


/*
Creates a thrust force on a body in the scene relative to its mass
*/
void create_thrust(scenepp_t *scenepp, vector_t *direction, body_t *body);


#endif // CUSTOM_FORCES_H