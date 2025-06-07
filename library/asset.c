#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <assert.h>

#include "asset.h"
#include "asset_cache.h"
#include "color.h"
#include "sdl_wrapper.h"

static list_t *ASSET_LIST = NULL;
const size_t INIT_CAPACITY = 5;
const size_t COLOR_CONVERSION = 255;
const size_t ALPHA_OPAQUE = 255;
SDL_Rect ARBITRARY_RECT = {.x = 0, .y = 500, .w = 50, .h = 50};

typedef struct asset {
  asset_type_t type;
  SDL_Rect bounding_box;
} asset_t;

typedef struct text_asset {
  asset_t base;
  TTF_Font *font;
  const char *text;
  color_t color;
} text_asset_t;

typedef struct image_asset {
  asset_t base;
  SDL_Texture *texture;
  body_t *body;
} image_asset_t;

/**
 * Allocates memory for an asset with the given parameters.
 *
 * @param ty the type of the asset
 * @param bounding_box the bounding box containing the location and dimensions
 * of the asset when it is rendered
 * @return a pointer to the newly allocated asset
 */
static asset_t *asset_init(asset_type_t ty, SDL_Rect bounding_box) {
  // This is a fancy way of malloc'ing space for an `image_asset_t` if `ty` is
  // ASSET_IMAGE, and `text_asset_t` otherwise.
  if (ASSET_LIST == NULL) {
    ASSET_LIST = list_init(INIT_CAPACITY, (free_func_t)asset_destroy);
  }
  asset_t *new =
      malloc(ty == ASSET_IMAGE ? sizeof(image_asset_t) : sizeof(text_asset_t));
  assert(new);
  new->type = ty;
  new->bounding_box = bounding_box;
  return new;
}

void asset_make_image_with_body(const char *filepath, body_t *body) {
  SDL_Texture *image_texture =
      (SDL_Texture *)asset_cache_obj_get_or_create(ASSET_IMAGE, filepath);
  image_asset_t *asset =
      (image_asset_t *)asset_init(ASSET_IMAGE, ARBITRARY_RECT);
  asset->texture = image_texture;
  asset->body = body;
  list_add(ASSET_LIST, (asset_t *)asset);
}

void asset_make_image(const char *filepath, SDL_Rect bounding_box) {
  SDL_Texture *image_texture =
      (SDL_Texture *)asset_cache_obj_get_or_create(ASSET_IMAGE, filepath);
  image_asset_t *asset = (image_asset_t *)asset_init(ASSET_IMAGE, bounding_box);
  asset->texture = image_texture;
  asset->body = NULL;
  list_add(ASSET_LIST, (asset_t *)asset);
}

void asset_make_text(const char *filepath, SDL_Rect bounding_box,
                     const char *text, color_t color) {
  TTF_Font *text_font =
      (TTF_Font *)asset_cache_obj_get_or_create(ASSET_TEXT, filepath);
  text_asset_t *asset = (text_asset_t *)asset_init(ASSET_TEXT, bounding_box);
  asset->font = text_font;
  asset->text = text;
  asset->color = color;
  list_add(ASSET_LIST, (asset_t *)asset);
}

void asset_show_text(const char *filepath, SDL_Rect bounding_box,
                     const char *text, color_t color) {
  TTF_Font *font = asset_cache_obj_get_or_create(ASSET_TEXT, filepath);
  SDL_Color sdl_color = (SDL_Color){.r = color.red * COLOR_CONVERSION,
                                    .g = color.green * COLOR_CONVERSION,
                                    .b = color.blue * COLOR_CONVERSION,
                                    .a = ALPHA_OPAQUE};
  SDL_Texture *message = sdl_get_text_texture(font, text, sdl_color);
  sdl_render_text(message, &bounding_box);
  SDL_DestroyTexture(message);
}

void asset_reset_asset_list() {
  if (ASSET_LIST != NULL) {
    list_free(ASSET_LIST);
  }
  ASSET_LIST = list_init(INIT_CAPACITY, (free_func_t)asset_destroy);
}

list_t *asset_get_asset_list() { return ASSET_LIST; }

void asset_remove_body(body_t *body) {
  list_t *list = asset_get_asset_list();
  size_t size = list_size(list);
  for (size_t i = 0; i < size; i++) {
    asset_t *asset = list_get(list, i);
    if (asset->type == ASSET_IMAGE && ((image_asset_t *)asset)->body == body) {
      list_remove(list, i);
      asset_destroy(asset);
      break;
    }
  }
}

void asset_render(asset_t *asset) {
  if (asset->type == ASSET_IMAGE) {
    image_asset_t *img = (image_asset_t *)asset;
    if (img->body != NULL) {
      SDL_Rect box = sdl_get_body_bounding_box(img->body);
      img->base.bounding_box = box;
    }
    sdl_render_image(img->texture, &img->base.bounding_box);
  } else if (asset->type == ASSET_TEXT) {
    text_asset_t *txt = (text_asset_t *)asset;
    color_t color = txt->color;
    SDL_Color sdl_color = (SDL_Color){.r = color.red * 255,
                                      .g = color.green * 255,
                                      .b = color.blue * 255,
                                      .a = 255};
    SDL_Texture *text_texture =
        sdl_get_text_texture(txt->font, txt->text, sdl_color);
    sdl_render_text(text_texture, &txt->base.bounding_box);

    SDL_DestroyTexture(text_texture);
  }
}

void asset_destroy(asset_t *asset) { free(asset); }
