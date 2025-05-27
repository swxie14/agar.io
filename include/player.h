#ifndef __PLAYER_H__
#define __PLAYER_H__

#include "list.h"
#include "color.h"
#include "scenepp.h"

typedef struct player {
  size_t player_ID;     // This should equal the index of this player's position
                        // within the player_list
  list_t *planet_list;  // a list of *body_t. These pointers point to but do not
                        // own (and thus do not have to free) all the planets
                        // (bodies) in the game beloinging to the player
  color_t player_color; // The color to which all new planets of this player
                        // should be assigned
} player_t;

player_t *player_init(size_t player_ID, color_t player_color);

void player_spawn(scenepp_t *scenepp, player_t *player, vector_t position);

void player_free(player_t *player);

#endif // #ifndef __PLAYER_H__