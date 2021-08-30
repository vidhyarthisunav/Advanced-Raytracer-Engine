#include "geom.h"
#include "render.h"
#include "shader.h"
#include <iostream>
#include <vector>
#include <fstream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <sstream>
#include <iomanip>
#include <math.h>
#include <vector>

using namespace std;
int n;
unsigned int wood;
unsigned int tiles;

unsigned char* convolve(unsigned char* data, int m, int n, int filter_type){
  
    //unsigned char data1[m*n*3];
    unsigned char* data1 = (unsigned char*)malloc(m*n*3*sizeof(char));
    
    if(filter_type == 0){ //box type filter
      for(int i = 0; i < m*n*3; i = i + 3){
          data1[i] = ((float)*(data + 2*i)       + (float)*(data + 2*i + 3) + (float)*(data + 2*i + 3*n)     + (float)*(data + 2*i + 3*n + 3))/4;
          data1[i+1] = ((float)*(data + 2*i + 1) + (float)*(data + 2*i + 4) + (float)*(data + 2*i + 3*n + 1) + (float)*(data + 2*i + 3*n + 4))/4;
          data1[i+2] = ((float)*(data + 2*i + 2) + (float)*(data + 2*i + 5) + (float)*(data + 2*i + 3*n + 2) + (float)*(data + 2*i + 3*n + 5))/4;
          if((i + 6)/3*n == 0){
            i = i + 3*n;
          }
      }
    } else if(filter_type == 1){ //triangle type filter
      data1 = data;
    }
    return data1;
}
int Geom::read(int filter_type, const char *filename)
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

   
   glEnable(GL_MULTISAMPLE);
   // position attribute
   glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9*sizeof(float), (void*)0);
   glEnableVertexAttribArray(0);

   // normal attribute
   glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 9*sizeof(float), (void*)(3 * sizeof(float)));
   glEnableVertexAttribArray(1);

   // texture attribute
   glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 9*sizeof(float), (void*)(6 * sizeof(float)));
   glEnableVertexAttribArray(2);

   // texture attribute
   glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, 9*sizeof(float), (void*)(8 * sizeof(float)));
   glEnableVertexAttribArray(3);


	glGenTextures(1, &wood);
	glBindTexture(GL_TEXTURE_2D, wood);

	// set the texture wrapping/filtering options (on the currently bound texture object)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	// load and generate the texture
	int width, height, nrChannels;
	unsigned char *data = stbi_load("textures/wood.jpg", &width, &height, &nrChannels, 0);
	if (data)
	{

    if(filter_type != 2){
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 12);

      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 4096, 2048, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 2048, 1024, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 1, GL_RGB, 2048, 1024, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 1024, 512, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 2, GL_RGB, 1024, 512, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 512, 256, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 3, GL_RGB, 512, 256, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 256, 128, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 4, GL_RGB, 256, 128, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 128, 64, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 5, GL_RGB, 128, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 64, 32, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 6, GL_RGB, 64, 32, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 32, 16, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 7, GL_RGB, 32,  16,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 16, 8, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 8, GL_RGB, 16,  8,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 8, 4, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 9, GL_RGB, 8,  4,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 4, 2, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 10, GL_RGB, 4,  2,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 2, 1, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 11, GL_RGB, 2,  1,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 1, 1, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 12, GL_RGB, 1,  1,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
    } else{
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      glGenerateMipmap(GL_TEXTURE_2D);
    }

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

    if(filter_type != 2){

  	  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 4);

      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1024, 1024, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 512, 512, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 1, GL_RGB, 512, 512, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 256, 256, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 2, GL_RGB, 256, 256, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 128, 128, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 3, GL_RGB, 128, 128, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 64, 64, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 4, GL_RGB, 64, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 32, 32, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 5, GL_RGB, 32, 32, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 16, 16, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 6, GL_RGB, 16, 16, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 8, 8, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 7, GL_RGB, 8, 8, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 4, 4, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 8, GL_RGB, 4,  4,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 2, 2, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 9, GL_RGB, 2,  2,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
      data = convolve(data, 1, 1, filter_type);
      glTexImage2D(GL_TEXTURE_2D, 10, GL_RGB, 1,  1,  0, GL_RGB, GL_UNSIGNED_BYTE, data);
    }else{
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      glGenerateMipmap(GL_TEXTURE_2D);
    }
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

int Geom::render(Renderer *renderer, glm::mat4 rendermat, glm::vec3 cam_pos) const
{
    renderer->useShader(shader);
    shader->setXform((const GLfloat*)glm::value_ptr(rendermat));
    
    GLint L = glGetUniformLocation(shader->id(), "camera");
    glProgramUniform3f(shader->id(), L, cam_pos[0], cam_pos[1], cam_pos[2]);

    glBindVertexArray(vao);

    glBindTexture(GL_TEXTURE_2D, tiles);  
    glDrawArrays(GL_TRIANGLES, 0, 36); // rendering floor

    glBindTexture(GL_TEXTURE_2D, wood);
    glDrawArrays(GL_TRIANGLES, 36, 216); // rendering table and rest  

    glClear(GL_DEPTH_BUFFER_BIT);
    glDrawArrays(GL_TRIANGLES,216, 41904); // rendering reflected objects

    glClear(GL_DEPTH_BUFFER_BIT);
    glDrawArrays(GL_TRIANGLES, 41904, n/3 - 41905); // rendering remaining objects
	
    return glGetError();
}
