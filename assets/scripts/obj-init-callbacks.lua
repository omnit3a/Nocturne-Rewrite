OBJF_SIZE	= 0
OBJF_VOLUME	= 1
OBJF_GRAVITY	= 2
OBJF_FLOW	= 3
OBJF_DISPERSAL	= 4
OBJF_IS_SOLID	= 5
OBJF_HARDNESS	= 6
OBJF_TEXTURE	= 7
OBJF_PHYSICS	= 8


function air_init_callback(object_id)
   obj_set_field(OBJF_SIZE	, object_id, 1)
   obj_set_field(OBJF_VOLUME	, object_id, 1)
   obj_set_field(OBJF_GRAVITY	, object_id, 9.8)
   obj_set_field(OBJF_FLOW	, object_id, 10)
   obj_set_field(OBJF_DISPERSAL	, object_id, 10)
   obj_set_field(OBJF_IS_SOLID	, object_id, 0)
   obj_set_field(OBJF_HARDNESS	, object_id, 0)
   obj_set_field(OBJF_TEXTURE	, object_id, 0)
   obj_set_field(OBJF_PHYSICS	, object_id, "template-physics-callback")
end

function grass_init_callback(object_id)
   obj_set_field(OBJF_SIZE	, object_id, 1)
   obj_set_field(OBJF_VOLUME	, object_id, 1)
   obj_set_field(OBJF_GRAVITY	, object_id, 9.8)
   obj_set_field(OBJF_FLOW	, object_id, 0)
   obj_set_field(OBJF_DISPERSAL	, object_id, 5)
   obj_set_field(OBJF_IS_SOLID	, object_id, 1)
   obj_set_field(OBJF_HARDNESS	, object_id, 0)
   obj_set_field(OBJF_TEXTURE	, object_id, 1)
   obj_set_field(OBJF_PHYSICS	, object_id, "template-physics-callback")
end

function air_init_callback(object_id)
   obj_set_field(OBJF_SIZE	, object_id, 1)
   obj_set_field(OBJF_VOLUME	, object_id, 0)
   obj_set_field(OBJF_GRAVITY	, object_id, 9.8)
   obj_set_field(OBJF_FLOW	, object_id, 0)
   obj_set_field(OBJF_DISPERSAL	, object_id, 0)
   obj_set_field(OBJF_IS_SOLID	, object_id, 1)
   obj_set_field(OBJF_HARDNESS	, object_id, 2)
   obj_set_field(OBJF_TEXTURE	, object_id, 2)
   obj_set_field(OBJF_PHYSICS	, object_id, "template-physics-callback")
end
