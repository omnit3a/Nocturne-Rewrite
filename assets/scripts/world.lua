WORLD_DATA_WIDTH	= 16
WORLD_DATA_LENGTH	= 16
WORLD_DATA_DEPTH	= 16
WORLD_DATA_SIZE		= WORLD_DATA_WIDTH * WORLD_DATA_LENGTH * WORLD_DATA_DEPTH

AIR_ID			= 0
GRASS_ID		= 1
STONE_ID		= 2


function generate_world()
   print("[LUA] Generating world...")
   local ground_level = 8
   for i=0,WORLD_DATA_SIZE do
      local x = i / (WORLD_DATA_LENGTH * WORLD_DATA_DEPTH)
      local y = (i / WORLD_DATA_DEPTH) % WORLD_DATA_LENGTH
      local z = i % WORLD_DATA_DEPTH

      if z < ground_level then
	 world_set_object_at(x, y, z, STONE_ID)
      elseif z == ground_level then
	 world_set_object_at(x, y, z, GRASS_ID)
      else
	 world_set_object_at(x, y, z, AIR_ID)
      end
   end
end

generate_world()

