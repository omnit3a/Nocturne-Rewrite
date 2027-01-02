// p_world.c
// handles world state
// 
// 
// created: 28/07/2026

// standard library
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

// external libraries
#include <lualib.h>
#include <lauxlib.h>

// internal headers
#include <project/p_world.h>
#include <engine/e_object_data.h>
#include <engine/e_scripting.h>

p_world_data_t world_data;

void p_world_data_init(int width, int length, int depth) {
  const int world_data_size = width * length * depth;
  world_data.objects = malloc(sizeof(int) * world_data_size);
  world_data.width = width;
  world_data.length = length;
  world_data.depth = depth;
  for (int i = 0 ; i < world_data_size ; i++) {
    world_data.objects[i] = 0;    
  }
}

void p_world_data_free() {
  free(world_data.objects);
}

p_world_data_t * p_world_data_get_all() {
  return &world_data;
}

e_object_data_t p_world_data_get_object_at(int x, int y, int z) {
  int index = x + world_data.length * (y + world_data.depth * z);
  int id_at = world_data.objects[index];
  return *e_object_data_get_object_def(id_at);
}

void p_world_data_set_object_at(int x, int y, int z, e_object_data_t * object) {
  int index = x + world_data.width * (y + world_data.depth * z);
  world_data.objects[index] = object->id;
}

p_world_pos_t p_world_1d_to_3d(p_world_data_t * data, int index) {
  int z = index % data->depth;
  int y = (index / data->depth) % data->length;
  int x = index / (data->length * data->depth);

  p_world_pos_t result = {
    z, y, x
  };
  
  return result;
}

int p_world_3d_to_1d(p_world_data_t * data, int x, int y, int z) {
  return x + data->width * (y + data->depth * z);
}

int p_world_scripting_cfunc_set_object(lua_State * context) {
  int x = (int) lua_tonumber(context, 1);
  int y = (int) lua_tonumber(context, 2);
  int z = (int) lua_tonumber(context, 3);
  int object_id = (int) lua_tonumber(context, 4);
  
  int index = p_world_3d_to_1d(&world_data, x, y, z);
  world_data.objects[index] = object_id;

  return 0;
}

void p_world_scripting_register_cfuncs(e_scripting_context_t * context) {
  lua_pushcfunction(context->context, p_world_scripting_cfunc_set_object);
  lua_setglobal(context->context, "world_set_object_at");
}
