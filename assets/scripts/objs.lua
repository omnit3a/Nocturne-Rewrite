TYPE_BLOCK	= 0
TYPE_ITEM	= 1

print("[LUA] Declaring objects...")
obj_register("Air", TYPE_BLOCK, "air_init_callback",
	     "template_interact_callback", 0)
obj_register("Grass", TYPE_BLOCK, "grass_init_callback",
	     "template_interact_callback", 1)
obj_register("Stone", TYPE_BLOCK, "stone_init_callback",
	     "template_interact_callback", 2)
