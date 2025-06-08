#ifndef __SCENEPP_H__
#define __SCENEPP_H__

#include "body.h"
#include "list.h"
#include "scene.h"

/**
 * scenepp_t (standing for scene plus plus) largely acts as a wrapper for
 * scene_t. Therefore, most functions in scenepp.h are very similar to those in
 * scene.h. The benefit of the scenepp_t is that it internally keeps track of
 * a player_list, each element of which points to every planet beloing to that
 * player, and a collision_list, each element of which points to a square region
 * of the screen, allowing for more efficient collision detection.
 *
 * With the appropriate implementations of scenepp_add_body,
 * scenepp_remove_body, and scenepp_tick, the various handler functions should
 * all be relatively simple. These three functions, along with planet_set_mass
 * and body_copy, should be sufficient in almost all cases.
 */
typedef struct scenepp {
  scene_t *scene; // Internally stores and owns all bodies in the game.
                  // scenepp_free will call scene_free tow free them all
                  // at the end.
  list_t
      *player_list; // a list of `player_t`s. The number of players (i.e the
                    // size of player_list) doesn't change throughout the game
  list_t *collision_list; // TODO: some sort of way to store which region of the
                          // screen each body is in Each element of this list is
                          // a list of body_t Make into a 2D array?
} scenepp_t;

/**
 * @brief Allocates memory for an empty scenepp (including the scene,
 * player_list, and collision_list) but does not populate them with any bodies.
 *
 * It is emscripten_main's responsibility to spawn the planets of players and
 * generate pellets.
 *
 * @return the new scenepp
 */
scenepp_t *scenepp_init(void);

/**
 * @brief Gets the number of bodies in a given scenepp.
 *
 * Since neither player_list nor collision_list own any bodies but only point
 * to bodies owned by the scene, scenepp_bodies simply returns the result of
 * scene_bodies.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @return the number of bodies added with scenepp_add_body()
 */
size_t scenepp_bodies(scenepp_t *scenepp);

/**
 * @brief Gets the body at a given index in a scenepp.
 * Asserts that the index is valid.
 *
 * In practice, this function should never be used because there is no
 * persistence of indicies as bodies get added to and removed from the
 * scenepp, and because all handler functions get passed a pointer to each
 * body rather than the index of that body (note that this also means
 * scenepp_remove_body has been modified to take the body pointer rather than
 * the index to the body).
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param index the index of the body in the scenepp (starting at 0)
 * @return a pointer to the body at the given index
 */
body_t *scenepp_get_body(scenepp_t *scenepp, size_t index);

/**
 * @brief Adds a body to a scenepp, taking ownership of the body.
 *
 * Specifically, the following operations are performed in order:
 * - Add the body to the scenepp's scene
 * - Based on the body's info's player_ID, add the `body` to the appropriate
 *   player inside the scenepp's player_list
 * - Based on the body's centroid, add the body to the appropriate collision
 *   region inside the scenepp's collision region list
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param body a pointer to the body to add to the scenepp
 */
void scenepp_add_body(scenepp_t *scenepp, body_t *body);

/**
 * @brief Removes and frees a body from the scenepp.
 *
 * Specifically, the following operations are performed in order:
 * - Call body_remove on the body, labelling it for freeing and removal from the
 *   scene the next time scenepp_tick (and thus scene_tick) is run. This will
 *   also remove all force creators acting on that body.
 * - Based on the body's info's player_ID, perform a linear search through the
 *   appropriate player inside the scenepp's player_list and remove the pointer
 *   of the body from the player's planet_list.
 * - Based on the body's centroid, perform a linear search through the
 *   appropriate collision region inside the scenepp's collision region list and
 *   remove the pointer of the body from the collision region list
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param body the body to be removed and freed
 */
void scenepp_remove_body(scenepp_t *scenepp, body_t *body);

/**
 * @brief Gets the closest player's body to a given body.
 *
 * This function loops through all players in the scenepp's player_list and
 * returns the first planet that is closest to the given body under a given
 * mass threshold. Returns NULL if there are no planets.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param body the body for which to find the closest player
 * @param mass_threshold the maximum mass of the player planet to be considered
 * @return a pointer to the closest player to the body
 */
body_t *scenepp_get_closest_player_body(scenepp_t *scenepp, body_t *body,
                                        double mass_threshold);

/**
 * @brief Gets a single pellet body in the scenepp and returns it.
 * This pellet can either be a random pellet, or the closest pellet
 * to the given body, depending on the `closest` parameter.
 * If there are no pellets in the scenepp, this function returns NULL.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param body the body for which to find nearby pellets
 * @param closet whether to return the closest pellet to the body
 * @return a pointer to a single nearby pellet.
 */
body_t *scenepp_get_pellet(scenepp_t *scenepp, body_t *body, bool closet);

/**
 * @brief Adds a force creator to a scenepp, to be invoked every time
 * scenepp_tick() is called.
 *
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
 * @brief Executes a tick of a given scenepp over a small time interval.
 *
 * Specifically, the following operations are performed in order:
 * - Call scene_tick on the scenepp's scene, which executes all force creators
 *    - If any bodies are marked for removal, scene_tick also removes them from
 *      the scene along with any force creators acting on them.
 * - Loop through all planets in the player_list, moving them if required to a
 *   different collision region based on their new centroid.
 * TODO: change this to also take in current_time so that recombine_time can
 * be compared to it
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 * @param dt the time elapsed since the last tick, in seconds
 */
void scenepp_tick(scenepp_t *scenepp, double dt);

/**
 * Releases memory allocated for a given scenepp (including the scene,
 * player_list, and collision_list) and all the bodies and force creators it
 * contains.
 *
 * @param scenepp a pointer to a scenepp returned from scenepp_init()
 */
void scenepp_free(scenepp_t *scenepp);

#endif // #ifndef __SCENEPP_H__
