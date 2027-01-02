// e_scripting.h
// created: 26/06/2026

#ifndef E_SCRIPTING_H_
#define E_SCRIPTING_H_

// external libraries
#include <lualib.h>
#include <lauxlib.h>
//#include <libs/fe/fe.h>

typedef struct e_scripting_context_s {
  lua_State * context;
} e_scripting_context_t;

// MAKE SURE THAT ONLY UNINITIALIZED MEMORY IS PASSED FOR `void ** memory_block`
e_scripting_context_t e_scripting_create_context(void);
void e_scripting_free_context(e_scripting_context_t * context);

void e_scripting_load_script(e_scripting_context_t * context, char * path);
void e_scripting_run_script(e_scripting_context_t * context, char * path);
void e_scripting_register_cfuncs(e_scripting_context_t * context);

#endif
