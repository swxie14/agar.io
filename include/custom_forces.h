#ifndef CUSTOM_FORCES_H
#define CUSTOM_FORCES_H

#include "body.h"
#include "scenepp.h"
#include "vector.h"
#include "config.h"

/*
Creates a thrust force on a body in the scene relative to its mass
*/
void create_thrust(scenepp_t *scenepp, vector_t *direction, body_t *body);


/*
Creates a drag force on a body opposite to its velocity
*/
void create_modified_drag(scenepp_t *scenepp, body_t *body);

#endif // CUSTOM_FORCES_H