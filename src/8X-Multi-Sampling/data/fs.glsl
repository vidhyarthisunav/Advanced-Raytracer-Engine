#version 330 core
in vec4 vcolor;
in vec3 Normal;
in vec3 fragPos;
in vec2 texCord;
in float id;
in vec3 cam;
in float i_type;
out vec4 fcolor;

uniform sampler2D ourTexture;

void main() {

   vec3 lightPos1 = vec3(75,75,75); 
   vec3 lightPos2 = vec3(-75,75,75); 
   vec3 lightPos3 = vec3(75,75,-75); 
   vec3 lightPos4 = vec3(-75,75,-75);
   vec3 norm;
   float ambientStrength = 0.5;
   vec3 ambient = ambientStrength * vec3(1.0f,1.0f,1.0f);
   if(id == 0){
   	norm = texture(ourTexture, texCord).rgb;
   	norm = normalize(norm * 2.0 - 1.0);
   } else {
        norm = normalize(Normal);
   } 	
   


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

   float spectral;
   if(i_type == 0){   //no illumination
      spectral = 0;
   }
   else if(i_type == 1){   //blinn - phong illumination model
      vec3 mid = normalize(((lightDir1 + lightDir2 + lightDir3 + lightDir4- 4*fragPos) + 4*(cam - fragPos))/2);
      spectral = mid[0]*norm[0] + mid[1]*norm[1] + mid[2]*norm[2];
   } else if(i_type == 2){ //cook - torrance illumination model
      float NDOTV = norm[0]*(cam[0] - fragPos[0]) + norm[1]*(cam[1] - fragPos[1]) + norm[2]*(cam[2] - fragPos[2]);
      float NDOTL1 = norm[0]*lightDir1[0] + norm[1]*lightDir1[1] + norm[2]*lightDir1[2];
      float NDOTL2 = norm[0]*lightDir2[0] + norm[1]*lightDir2[1] + norm[2]*lightDir2[2];
      float NDOTL3 = norm[0]*lightDir3[0] + norm[1]*lightDir3[1] + norm[2]*lightDir3[2];
      float NDOTL4 = norm[0]*lightDir4[0] + norm[1]*lightDir4[1] + norm[2]*lightDir4[2];
      float A = 16;
      spectral = (A/NDOTV);
   }


   vec3 result = (ambient + diffuse + vec3(spectral, spectral, spectral))*vec3(vcolor[0], vcolor[1], vcolor[2]);

   /*if(id == 0){
	fcolor = vec4(result, vcolor[3]);
   }
   else */if(id == 1 || id == 0){
   	fcolor = texture(ourTexture, texCord)*vec4(result, 1.0);
   } else{
        fcolor = vec4(result, vcolor[3]);
   }

}
