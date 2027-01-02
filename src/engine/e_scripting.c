// e_scripting.c
// handles embedding of fe scripting language
// 
// 
// created: 26/06/2026

// standard library
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

// external libraries
#include <lualib.h>
#include <lauxlib.h>
//#include <libs/fe/fe.h>

// internal headers
#include <engine/e_scripting.h>
#include <engine/e_debug.h>
#include <engine/e_object_data.h>

e_scripting_context_t e_scripting_create_context(void) {
  e_scripting_context_t output_context;

  lua_State * context = luaL_newstate();

  if (context == NULL) {
    e_debug_init_sequence_failure(E_DEBUG_SUBSYSTEM_SCRIPTING, 1, 1, "Lua");
    exit(1);
  } else {
    e_debug_init_sequence_success(E_DEBUG_SUBSYSTEM_SCRIPTING, 1, 1, "Lua");
  }

  luaL_openlibs(context);
  output_context.context = context;

  return output_context;
}

void e_scripting_free_context(e_scripting_context_t * context) {
  lua_close(context->context);
}

void e_scripting_load_script(e_scripting_context_t * context, char * path) {  
  luaL_loadfile(context->context, path);
  lua_pcall(context->context, 0, 0, 0);
}

void e_scripting_run_script (e_scripting_context_t * context, char * path) {
  luaL_dofile(context->context, path);
  lua_pcall(context->context, 0, 0, 0);
}

int e_scripting_cfunc_register_object_def (lua_State * context) {
  const char * obj_name = lua_tostring(context, 1);
  const e_object_data_type_e type = (int) lua_tonumber(context, 2);
  const char * init_callback_name = lua_tostring(context, 3);
  const char * interact_callback_name = lua_tostring(context, 4);
  const int id = (int) lua_tonumber(context, 5);
    
  // create registration for object def
  e_object_data_t object_info = {
    (char *) obj_name,
    type,
    (char *) init_callback_name,
    (char *) interact_callback_name,
    NULL,
    id,
    id
  };

  object_info.id = id;
  
  e_object_data_def_register(id, object_info);
  e_object_data_set_object_def(&object_info, id);
  // report to the user that the object was registered
  e_debug_script_registered_obj_def(&object_info);

  // run initialization callback
  lua_getglobal(context, init_callback_name);
  lua_pushinteger(context, id);
  lua_pcall(context, 1, 0, 0);
  
  return 0;
}

int e_scripting_cfunc_obj_interact_callback (lua_State * context) {
  const int id = (int) lua_tonumber(context, 1);
  const int interact_type = (int) lua_tonumber(context, 2);

  lua_getglobal(context, e_object_data_get_object_def(id)->interact_callback);
  lua_pushinteger(context, interact_type);
  lua_pcall(context, 1, 0, 0);
   
  return 0;
}

int e_scripting_cfunc_obj_set_field (lua_State * context) {
  const e_object_data_fields_e field_id = (int) lua_tonumber(context, 1);
  const int id = (int) lua_tonumber(context, 2);

  e_object_data_t * temp_obj = e_object_data_get_object_def(id);

  switch (field_id) {
    case FI_SIZE:
      temp_obj->size = (float) lua_tonumber(context, 3);
      break;
    case FI_VOLUME:
      temp_obj->volume = (float) lua_tonumber(context, 3);
      break;
    case FI_GRAVITY:
      temp_obj->physics.gravity = (float) lua_tonumber(context, 3);
      break;
    case FI_FLOW:
      temp_obj->physics.as_non_solid.flow = (float) lua_tonumber(context, 3);
      break;
    case FI_DISPERSAL:
      temp_obj->physics.as_non_solid.dispersal = (float) lua_tonumber(context, 3);
      break;
    case FI_IS_SOLID:
      temp_obj->physics.is_solid = ((int) lua_tonumber(context, 3)) >= 1;
      break;
    case FI_HARDNESS:
      temp_obj->physics.hardness = (int) lua_tonumber(context, 3);
      break;
    case FI_TEXTURE:
      temp_obj->texture_uv = (int) lua_tonumber(context, 3);
      break;
    case FI_PHYSICS:
      temp_obj->physics_callback = (char *) lua_tostring(context, 3);
      break;
    default:
      // TODO: Add error handling for this
      printf("Unrecognized field-id: %d\n", field_id);
      break;
  }

  e_object_data_set_object_def(temp_obj, id);

  return 0;
}

// copy all fields of object <inheriter_id> into object <id> 
int e_scripting_cfunc_inherit_obj_fields (lua_State * context) {
  const int id = (int) lua_tonumber(context, 1);
  const int inheriter_id = (int) lua_tonumber(context, 2);

  e_object_data_t * inheritance = e_object_data_get_object_def(inheriter_id);
  e_object_data_set_object_def(inheritance, id);

  return 0;
}

void e_scripting_register_cfuncs (e_scripting_context_t * context) {
  lua_pushcfunction(context->context, e_scripting_cfunc_register_object_def);
  lua_setglobal(context->context, "obj_register");

  lua_pushcfunction(context->context, e_scripting_cfunc_obj_interact_callback);
  lua_setglobal(context->context, "obj_interact_callback");

  lua_pushcfunction(context->context, e_scripting_cfunc_obj_set_field);
  lua_setglobal(context->context, "obj_set_field");

  lua_pushcfunction(context->context, e_scripting_cfunc_inherit_obj_fields);
  lua_setglobal(context->context, "obj_inherit_fields");
}
