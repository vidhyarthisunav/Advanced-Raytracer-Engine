#pragma once

#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>

class Renderer;
class Shader;

class GeomBase {

public:
   virtual int render(Renderer *renderer, glm::mat4 rendermat, glm::vec3 cam_pos) const = 0;
   virtual int read(int filter_type, const char *filename) = 0;
   void attachshader(Shader *shad) { shader = shad; }

protected:
   GLuint vao;
   Shader *shader;
}; 
