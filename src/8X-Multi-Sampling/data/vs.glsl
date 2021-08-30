#version 410

layout(location = 0) in vec3 vp;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 texture;
layout(location = 3) in float id_;

out vec4 vcolor;
out vec3 Normal;
out vec3 fragPos;
out vec2 texCord;
out float id;
out vec3 cam;
out float i_type;
uniform vec3 camera;
uniform mat4 MVP;
uniform vec3 illumination_type;

void main() {
   cam = camera;
   gl_Position =  MVP * vec4(vp,1.0);
  
   Normal = aNormal;
   texCord = texture;
   fragPos = vp;
   id = id_;
   i_type = illumination_type[0];

   if(id == 0) // floor
      vcolor = vec4(2.5, 2.5, 1.5, 1.0);

   else if(id == 1) // table
      vcolor = vec4(1, 1, 1, 0.8);

   else if(id == 2) // ref silver plate
      vcolor = vec4(0.75, 0.75, 0.75, 0.6);

   else if(id == 12) // silver plate
      vcolor = vec4(0.75, 0.75, 0.75, 1.0);

   else if(id == 3)// ref bright orange
      vcolor = vec4(1, 0.647, 0, 0.6);

   else if(id == 13)// bright orange
      vcolor = vec4(1, 0.647, 0, 1.0);

   else if(id == 4) // ref wine red
      vcolor = vec4(0.694, 0.0706, 0.15, 0.6);

   else if(id == 14) // wine red
      vcolor = vec4(0.694, 0.0706, 0.15, 1.0);

   else if(id == 5) // ref sky blue
      vcolor = vec4(0.53, 0.81, 0.98, 0.6);

   else if(id == 15) // sky blue
      vcolor = vec4(0.53, 0.81, 0.98, 1.0);

   else if(id == 6) // ref colourless
      vcolor = vec4(1, 1, 1, 0.3);

   else if(id == 16) // colourless
      vcolor = vec4(1, 1, 1, 0.3); 

   else if(id == 7 || id == 8 || id == 9 || id == 10 || id == 17 || id == 18 || id == 19 || id == 20) // tumblers
      vcolor = vec4(1, 1, 1, 0.4);   

   else if(id == 11) // golden bowl
      vcolor = vec4(1.0, 0.84, 0, 1.0);

   else // ref golden bowl
      vcolor = vec4(1.0, 0.84, 0, 0.7);

}
