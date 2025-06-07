#ifndef __PLAYER_H__
#define __PLAYER_H__

#include "color.h"
#include "list.h"
#include "scenepp.h"

typedef enum {
  USER,      // A player controlled by a user
  DUMB_BOT,  // A player that takes random actions
  SMART_BOT, // A player that takes actions based on the current state of the
             // game
} player_type_t;

// The struct that acts as the elements of the player_list inside the scenepp.
// Used to make operations involving players simpler.
// A player can either be user controlled (user) or computer controlled (bot)
typedef struct player {
  size_t player_ID;     // Unique ID for each player.
                        // This should equal the index of this player's position
                        // within the player_list of the scenepp
  list_t *planet_list;  // a list of *body_t. These pointers point to but do not
                        // own (and thus do not have to free) all the planets
                        // (bodies) in the game beloinging to this player
  color_t player_color; // The color to which all new planets of this player
                        // should be assigned. Remains fixed throughout the game
  vector_t *player_direction; // Unit vector of the direction to apply thrust
  player_type_t
      player_type; // The type of the player, e.g. user, dumb bot, smart bot
  body_t *target;  // The body that this player is currently targeting, if any.
                   // if there is no current target, this is NULL.
                   // Also, this is NULL for the user players
} player_t;

/**
 * @brief Allocates memory for and returns an empty player_t.
 *
 * Since the scenepp's player_list has a fixed number of players, the only place
 * where this function should be called is scenepp_init. It is scenepp_init's
 * responsibility to ensure that the provided `player_ID`s are unique and match
 * the index within the player_list. It is also scenepp_init's responsibility
 * to call player_spawn to spawn the initial planet for each player.
 *
 * @param player_ID a unique ID for the player matching its index in player_list
 * @param player_color The color to which all new planets of this player
 *                     should be assigned.
 * @param player_type The type of the player, e.g. user, dumb bot, smart bots
 */
player_t *player_init(size_t player_ID, color_t player_color,
                      player_type_t player_type);

/**
 * @brief Adds a new planet to the scenepp at a random location with a
 * player_ID matching that of the passed in `player`.
 *
 * This function should be called during initialization to spawn one planet for
 * each player and whenever the number of planets of a player goes to 0 (so that
 * the player respawns).
 */
void player_spawn(scenepp_t *scenepp, player_t *player);

/**
 * @brief Returns the total mass of all planets in the player's planet_list.
 *
 * @param player the player whose planets' mass should be summed
 * @return the total mass of all planets in the player's planet_list
 */
size_t player_get_mass(player_t *player);

/**
 * @brief frees the provided player_t without freeing the bodies which its
 * planet_list points to.
 *
 * The planet_list of the player_t is freed by calling list_free on it, which
 * in turn calls the freer passed in during list_init on every element of the
 * planet_list. However, since player_init passed in NULL as the freer during
 * list_init, the planets do not get freed. This is as intended, because the
 * planet_list does not own the planets, and it is rather the responsibility of
 * the scene_t within the scenepp to free them.
 */
void player_free(player_t *player);

#endif // #ifndef __PLAYER_H__