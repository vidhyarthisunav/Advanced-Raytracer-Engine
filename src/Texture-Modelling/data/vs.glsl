#version 410

layout(location = 0) in vec3 vp;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 texture;

out vec4 vcolor;
out vec3 Normal;
out vec3 fragPos;
out vec2 texCord;
uniform mat4 MVP;

void main() {

   gl_Position =  MVP * vec4(vp,1.0);
  
   Normal = aNormal;
   texCord = texture;
   fragPos = vp;

   if(gl_VertexID < 36) // floor
      vcolor = vec4(0.26, 0.26, 0.26, 1.0);

   else if(gl_VertexID < 216) // table
      vcolor = vec4(0.64, 0.165, 0.165, 1.0);
   
   else if(gl_VertexID < 1080) // silver plate
      vcolor = vec4(0.75, 0.75, 0.75, 1.0); 

   else if(gl_VertexID < 2376) // bright orange
      vcolor = vec4(1, 0.647, 0, 1.0);

   else if(gl_VertexID < 3672) // wine red
      vcolor = vec4(0.694, 0.0706, 0.15, 1.0);

   else if(gl_VertexID < 4968) // sky blue
      vcolor = vec4(0.53, 0.81, 0.98, 1.0);

   else if(gl_VertexID < 6264) // colourless
      vcolor = vec4(1, 1, 1, 0.05);  

   else if(gl_VertexID < 11448) // tumblers
      vcolor = vec4(0.5, 0.5, 0.5, 0.4);   

   else // golden bowl
      vcolor = vec4(1.0, 0.84, 0, 1.0);
}
