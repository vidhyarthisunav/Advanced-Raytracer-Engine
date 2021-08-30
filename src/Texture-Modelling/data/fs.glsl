#version 330 core
in vec4 vcolor;
in vec3 Normal;
in vec3 fragPos;
in vec2 texCord;
out vec4 fcolor;

uniform sampler2D ourTexture;

void main() {

   
   vec3 lightPos1 = vec3(75,75,75); 
   vec3 lightPos2 = vec3(-75,75,75); 
   vec3 lightPos3 = vec3(75,75,-75); 
   vec3 lightPos4 = vec3(-75,75,-75);  

   float ambientStrength = 0.1;
   vec3 ambient = ambientStrength * vec3(1.0f,1.0f,1.0f);
   vec3 norm = normalize(Normal);

   vec3 lightDir1 = normalize(lightPos1 - fragPos);
   vec3 lightDir2 = normalize(lightPos2 - fragPos);
   vec3 lightDir3 = normalize(lightPos3 - fragPos);
   vec3 lightDir4 = normalize(lightPos4 - fragPos);   

   float dot = norm[0]*lightDir1[0] + norm[1]*lightDir1[1] + norm[2]*lightDir1[2] +
               norm[0]*lightDir2[0] + norm[1]*lightDir2[1] + norm[2]*lightDir2[2] +
               norm[0]*lightDir3[0] + norm[1]*lightDir3[1] + norm[2]*lightDir3[2] +
               norm[0]*lightDir4[0] + norm[1]*lightDir4[1] + norm[2]*lightDir4[2];

   float diff = max(dot, 0.0);
   vec3 diffuse = diff * vec3(1.0f,1.0f,1.0f);
   vec3 result = (ambient + diffuse)*vec3(vcolor[0], vcolor[1], vcolor[2]);
   if(texCord[0] != -1){
	fcolor = texture(ourTexture, texCord)*vec4(result, 1.0);
   } else {
        fcolor = vec4(result, vcolor[3]);
   }  

}
