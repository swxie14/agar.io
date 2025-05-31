#include "custom_forces.h"
#include "body.h"
#include "vector.h"
#include "scenepp.h"
#include "stdio.h"



void thrust_creator(void *aux, list_t *bodies) {
    vector_t *direction = (vector_t *)aux;
    body_t *body = (body_t *)list_get(bodies, 0);
    double mass = body_get_mass(body);

    vector_t thrust_force = vec_multiply(10000, *direction);
    vector_t velocity = body_get_velocity(body);
    printf("Thrust Force %f, %f ;", thrust_force.x, thrust_force.y);
    // Apply the thrust force to the body
    body_add_force(body, thrust_force);
    //sprintf("TEST\n");
    //body_set_velocity(body, thrust_force);
}


void create_thrust(scenepp_t *scenepp, vector_t *direction, body_t *body) {
    // Create a force creator that applies thrust based on the direction
    //force_creator_t thrust_force_creator = (force_creator_t)thrust_creator;
    list_t *bodies = list_init(1, NULL); // Create a list to hold the body
    list_add(bodies, body); // Add the body to the list
    
    // // Add the force creator to the scenepp
    printf("Adding thrust force creator\n");
    scenepp_add_force_creator(scenepp, thrust_creator, (void *)direction, bodies, NULL);
}




