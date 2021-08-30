#include "geom.h"
#include "render.h"
#include "shader.h"
#include <iostream>
#include <vector>
#include <fstream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;
int n;
unsigned int wood;
unsigned int tiles;
int Geom::read(const char *filename)
{  
   vector<float> pts;
   string line;
   ifstream mesh("mesh.txt", ios_base::in);
   if(mesh.is_open()){
      float a;
      while (mesh >> a){
         pts.push_back(a);
        // cout << a <<'\n';
      }
   } else {
      cout << "Unable  to open file";
   } 
   n = pts.size();
   float points[n];
   for(int i = 0 ; i < n ; i++){
      points[i] = pts[i];
   }

   GLuint vbo = 0;
   glGenBuffers(1, &vbo);
   glBindBuffer(GL_ARRAY_BUFFER, vbo);
   glBufferData(GL_ARRAY_BUFFER, n* sizeof(float), points, GL_STATIC_DRAW);

   glGenVertexArrays(1, &vao);
   glBindVertexArray(vao);
   glEnableVertexAttribArray(0);
   glBindBuffer(GL_ARRAY_BUFFER, vbo);

   // position attribute
   glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)0);
   glEnableVertexAttribArray(0);

   // normal attribute
   glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(3 * sizeof(float)));
   glEnableVertexAttribArray(1);

   // texture attribute
   glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(6 * sizeof(float)));
   glEnableVertexAttribArray(2);    
	



	glGenTextures(1, &wood);
	glBindTexture(GL_TEXTURE_2D, wood);
	// set the texture wrapping/filtering options (on the currently bound texture object)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	// load and generate the texture
	int width, height, nrChannels;
	unsigned char *data = stbi_load("textures/wood.jpeg", &width, &height, &nrChannels, 0);
	if (data)
	{
	    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	    glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
	    std::cout << "Failed to load wood texture" << std::endl;
	}
	stbi_image_free(data);

	glGenTextures(2, &tiles);
	glBindTexture(GL_TEXTURE_2D, tiles);
	// set the texture wrapping/filtering options (on the currently bound texture object)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	// load and generate the texture
	data = stbi_load("textures/tiles.jpg", &width, &height, &nrChannels, 0);
	if (data)
	{
	    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	    glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
	    std::cout << "Failed to load tiles texture" << std::endl;
	}
	stbi_image_free(data);




   glBindVertexArray(vao);
	
   shader = new Shader("data/vs.glsl", "data/fs.glsl"); 
   // shader = new Shader();

   return vao;
}

int Geom::render(Renderer *renderer, glm::mat4 rendermat) const
{
    renderer->useShader(shader);
    shader->setXform((const GLfloat*)glm::value_ptr(rendermat));
    
    glBindTexture(GL_TEXTURE_2D, tiles);  
    
    glBindVertexArray(vao);

    glDrawArrays(GL_TRIANGLES, 0, 35); // rendering floor
    glBindTexture(GL_TEXTURE_2D, wood);

    glDrawArrays(GL_TRIANGLES, 36, n/3 - 36); // rendering table and rest  
	
    return glGetError();
}
