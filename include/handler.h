#ifndef __HANDLER_H__
#define __HANDLER_H__

#include "scenepp.h"
#include "sdl_wrapper.h"
#include "state.h"

/**
 * Function to be called on every key event. Performs the following:
 * - If the key is a movement key, updates, the movement_key_register within
 *   the state
 * - Else, calls the appropriate handler function based on the key
 *
 * @param key a character indicating which key was pressed
 * @param type the type of key event (KEY_PRESSED or KEY_RELEASED)
 * @param held_time if a press event, the time the key has been held in seconds
 */
void on_key(char key, key_event_type_t type, double held_time, state_t *state);

/**
 * @brief Creates and adds a new pellet to the scenepp
 *
 * Generates a pellet at a random location within the game boundaries
 * and adds it to the provided scenepp.
 */
void new_pellet_handler(scenepp_t *scenepp);

/**
 * Updates the player_direction of the users based onthe movement_key_register
 * within the scene
 * TODO: move to another file?
 */
void user_movement_updater(state_t *state);

/**
 * @brief detects all coverings of planets over other bodies and calls the
 * appropriate handler functions.
 *
 * This function loops over all the bodies within the scenepp, focusing only on
 * the planets, and, with a second loop, detects whether they completely cover
 * any of the other bodies. If so, the appropriate handling is performed. Note
 * that any removed bodies (including those whose mass and thus radius have
 * increased) still remain in the scene until the next call of scenepp_tick.
 */
void cover_detector(scenepp_t *scenepp);

/**
 * Loops through all players in the player list and respawns any player that has
 * no remaining planets.
 */
void player_respawn_if_needed(scenepp_t *scenepp);

/**
 * Loops through all bots and determines their actions based on the current
 * state of the game. This function is called once per frame.
 *
 * @param scenepp the scenepp containing all the players and bodies
 */
void bot_action_generator(scenepp_t *scenepp);

/**
 * Computes total mass of every player and updates the on-screen leaderboard
 * accordingly. This funciton is called once per frame.
 *
 * @param leaderboard_rect - the portion of the screen that contains the
 * leaderboard
 * @param scenepp - the scenepp containing all the players and bodies
 */
void update_leaderboard(SDL_Rect *leaderboard_rect, scenepp_t *scenepp);

#endif // #ifndef __HANDLER_H__