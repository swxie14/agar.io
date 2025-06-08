#ifndef __HANDLER_H__
#define __HANDLER_H__

#include "scenepp.h"
#include "sdl_wrapper.h"
#include "state.h"

/**
 * Function to be called on every key event. Performs the following:
 * - If the key is a movement key, updates, the key_register within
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
 * @brief Creates and adds a new virus to the scenepp
 *
 * Generates a virus at a random location within the game boundaries
 * and adds it to the provided scenepp.
 */
void new_virus_handler(scenepp_t *scenepp);

/**
 * Updates the player_direction of the users based onthe key_register
 * within the scene
 * TODO: move to another file?
 */
void user_key_updater(state_t *state);

/**
 * @brief detects all coverings of planets over other bodies and calls the
 * appropriate handler functions.
 *
 * This function loops over all the bodies within the scenepp, focusing only on
 * the planets, and, with an inner loop, detects whether they completely cover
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
 * @brief loops through all the bots and generates their actions, including
 * movement and abilities
 *
 * This function looks at the target field of each player_t that describes a
 * bot, a value of NULL being interpreted as either no target. If there is
 * currently a target, the bot continues to follow that target. If there is
 * not, a dumb bots finds a new target via the following precedence:
 *    1. a random player that happens to have a planet0 smaller than the bot's
 *       player0
 *    2. nearby pellet
 *    3. its own player0
 * This function then updates the player_direction field of the player_t to
 * go towards the target's centroid.
 * 
 * Smart bots, on the other hand:
 * - Consider targeting only the nearest player under a mass threshold
 * - Target the nearest pellet rather than a random one
 * - Have the ability to split to catch up to the target if the target is nearby
 */
void bot_action_generator(scenepp_t *scenepp);

/**
 * Computes total mass of every player and sorts the on-screen leaderboard
 * accordingly. The leaderboard consists of a list of SDL_Rect pointers.
 * The first element is the rectangle for the full leaderboard, which contains
 * a background image, and the rest are rectangles for each player, which
 * contain the font rendered text of the player's ID, type, and mass.
 *
 * This function does not modify the asset_list, but rather directly displays
 * the text to the screen. Therefore this function must be called after
 * rendering all other bodies and images so that it is on top of everything
 * else.
 *
 * @param leaderboard_rect - a pointer to an array of SDL_Rect pointers that
 * specify the location of the leaderboard and player positions
 * @param scenepp - the scenepp containing all the players and bodies
 */
void update_leaderboard(SDL_Rect **leaderboard_rect, scenepp_t *scenepp);

#endif // #ifndef __HANDLER_H__