#ifndef __SCENEPP_H__
#define __SCENEPP_H__

#include "body.h"
#include "list.h"
#include "scene.h"

typedef struct scenepp {
  scene_t *scene;      // Internally stores and owns all bodies in the game.
                       // scene_free will free them all at the end
  list_t *player_list; // a list of player_t; number of players doesn't change
                       // throughout the game
  list_t *collision_list; // some sort of way to store which region of the
                          // screen each body is in Each element of this list is
                          // a list of body_t Make into a 2D array?
} scenepp_t;

/**
 * A function which adds some forces or impulses to bodies,
 * e.g. from collisions, gravity, or spring forces.
 * @param aux an auxiliary value that can store parameters or state
 * @param bodies a list of bodies acted upon by the force
 */
typedef void (*force_creator_t)(void *aux, list_t *bodies);

/**
 * Allocates memory for an empty scenepp.
 * Makes a reasonable guess of the number of bodies to allocate space for.
 * Asserts that the required memory is successfully allocated.
 *
 * @return the new scenepp
 */
scenepp_t *scenepp_init(void);

/**
 * Gets the number of bodies in a given scenepp.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @return the number of bodies added with scenepp_add_body()
 */
size_t scenepp_bodies(scenepp_t *scenepp);

/**
 * Gets the body at a given index in a scenepp.
 * Asserts that the index is valid.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param index the index of the body in the scenepp (starting at 0)
 * @return a pointer to the body at the given index
 */
body_t *scenepp_get_body(scenepp_t *scenepp, size_t index);

/**
 * Adds a body to a scenepp, taking ownership of the body.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param body a pointer to the body to add to the scenepp
 */
void scenepp_add_body(scenepp_t *scenepp, body_t *body);

/**
 * @deprecated Use body_remove() instead
 *
 * Removes and frees the body at a given index from a scenepp.
 * Asserts that the index is valid.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param index the index of the body in the scenepp (starting at 0)
 */
void scenepp_remove_body(scenepp_t *scenepp, size_t index);

/**
 * Adds a force creator to a scenepp,
 * to be invoked every time scenepp_tick() is called.
 * The auxiliary value is passed to the force creator each time it is called.
 * The force creator is registered with a list of bodies it applies to,
 * so it can be removed when any one of the bodies is removed.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param force_creator a force creator function
 * @param aux an auxiliary value to pass to `force_creator` when it is called
 * @param bodies the list of bodies affected by the force creator.
 * The force creator will be removed if any of these bodies are removed.
 * This list does not own the bodies, so its freer must be NULL.
 * However, the scenepp *does* take ownership of the list_t `bodies`.
 * @param freer the function to free the aux object if it is not NULL
 */
void scenepp_add_force_creator(scenepp_t *scenepp,
                               force_creator_t force_creator, void *aux,
                               list_t *bodies, free_func_t freer);

/**
 * Executes a tick of a given scenepp over a small time interval.
 * This requires executing all the force creators
 * and then ticking each body (see body_tick()).
 * If any bodies are marked for removal, they are removed from the scenepp
 * and freed, along with any force creators acting on them.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param dt the time elapsed since the last tick, in seconds
 */
void scenepp_tick(scenepp_t *scenepp, double dt);

/**
 * Releases memory allocated for a given scenepp
 * and all the bodies and force creators it contains.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 */
void scenepp_free(scenepp_t *scenepp);

#endif // #ifndef __SCENEPP_H__
