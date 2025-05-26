#include "body.h"
#include "list.h"
#include "color.h"
#include "consts.h"


player_t *player_init(size_t player_ID, color_t player_color){
    player_t *player = malloc(sizeof(player_t));
    player->planet_list = list_init(INITIAL_CAPACITY, body_free);
    player->player_color = player_color;
    return player;
}


void player_free(player_t *player){
    list_free(player->planet_list);
    free(player);
}