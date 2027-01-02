INTERACTION_DESTROY = 0
INTERACTION_CREATE = 1
INTERACTION_USE = 2

function template_interact_callback(i_type)
   if i_type == INTERACTION_DESTROY then
      print("object_destroy")
   elseif i_type == INTERACTION_CREATE then
      print("object_create")
   elseif i_type == INTERACTION_USE then
      print("object_use")
   else
      print("unknown interaction type")
   end
end
