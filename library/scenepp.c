#include <stdlib.h>

#include "body.h"
#include "list.h"
#include "scene.h"
#include "scenepp.h"

scenepp_t *scenepp_init() {
  scenepp_t *scenepp = malloc(sizeof(scenepp_t));
  scenepp->scene = scene_init();

  return scenepp;
}

size_t scenepp_bodies(scenepp_t *scenepp) {
  return scene_bodies(scenepp->scene);
}

body_t *scenepp_get_body(scenepp_t *scenepp, size_t index) {
  return scene_get_body(scenepp->scene, index);
}

void scenepp_add_body(scenepp_t *scenepp, body_t *body) {
  scene_add_body(scenepp->scene, body);
}

void scenepp_remove_body(scenepp_t *scenepp, size_t index) {
  scene_remove_body(scenepp->scene, index);
}

void scenepp_add_force_creator(scenepp_t *scenepp,
                               force_creator_t force_creator, void *aux,
                               list_t *bodies, free_func_t freer) {

  scene_add_force_creator(scenepp->scene, force_creator, aux, bodies, freer);
}

void scenepp_tick(scenepp_t *scenepp, double dt) {
  scene_tick(scenepp->scene, dt);
}

void scenepp_free(scenepp_t *scenepp) {
  scene_free(scenepp->scene);
  free(scenepp);
}