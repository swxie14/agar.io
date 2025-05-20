#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <assert.h>

#include "asset_cache.h"
#include "list.h"
#include "sdl_wrapper.h"

static list_t *ASSET_CACHE;

const size_t FONT_SIZE = 18;
const size_t INITIAL_CAPACITY = 5;

typedef struct {
  asset_type_t type;
  const char *filepath;
  void *obj;
} entry_t;

static void asset_cache_free_entry(entry_t *entry) {
  if (entry->type == ASSET_IMAGE) {
    SDL_DestroyTexture((SDL_Texture *)entry->obj);
  } else if (entry->type == ASSET_TEXT) {
    TTF_CloseFont((TTF_Font *)entry->obj);
  }
  free(entry);
}

void asset_cache_init() {
  ASSET_CACHE =
      list_init(INITIAL_CAPACITY, (free_func_t)asset_cache_free_entry);
}

void asset_cache_destroy() { list_free(ASSET_CACHE); }

entry_t *corresponds_to_file_path(asset_type_t ty, const char *filepath) {
  size_t num_files = list_size(ASSET_CACHE);
  for (size_t i = 0; i < num_files; i++) {
    entry_t *entry = (entry_t *)list_get(ASSET_CACHE, i);
    if (strcmp(filepath, entry->filepath) == 0) {
      assert(ty == entry->type);
      return entry;
    }
  }
  return NULL;
}

void *asset_cache_obj_get_or_create(asset_type_t ty, const char *filepath) {
  entry_t *entry = corresponds_to_file_path(ty, filepath);
  if (entry == NULL) {
    entry = malloc(sizeof(entry_t));
    entry->type = ty;
    entry->filepath = filepath;
    if (ty == ASSET_IMAGE) {
      SDL_Texture *texture = sdl_get_image_texture(filepath);
      entry->obj = texture;
    } else if (ty == ASSET_TEXT) {
      TTF_Font *font = TTF_OpenFont("assets/Cascadia.ttf", FONT_SIZE);
      entry->obj = font;
    }
    list_add(ASSET_CACHE, entry);
  }

  assert(ty == ASSET_IMAGE || ty == ASSET_TEXT);
  return entry->obj;
}
