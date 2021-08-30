#include <stdio.h>
#include "GL/glew.h"

#include "uiGLFW.h"
#include "gwindowGLFW.h"
#include "render.h"
#include "scene.h"

int main( int argc, char* args[] )
{
   gWindow_GLFW window("COL781 Assignment-3"); // Create a window. Use default OpenGL settings.

   int M, m;
   glGetIntegerv(GL_MAJOR_VERSION, &M);
   glGetIntegerv(GL_MINOR_VERSION, &m);
   printf("OpenGL version: %d.%d\n", M, m);

   int filter_value = 0;
   char filter_type = *args[1];
   
   if(filter_type == 'b') {filter_value = 0; printf("Box type filter implemented\n");}
   else if(filter_type == 't') {filter_value = 1; printf("Triangle type filter implemented\n");}
   else if(filter_type == 'u') {filter_value = 2; printf("Computer Generated Mipmaps\n");}
   else printf("Error: Wrong filter type\nBox type filter implemented\n");

   Scene scene(filter_value);                 // Should come from a file. Temporary scene, with default shader
   Renderer renderer(window.Width(), window.Height(), &scene); // Renderer renders scene from its camera
   UI_GLFW ui(&renderer, &window);	// User interface: intermediary between a renderer and a window
   window.renderloop(renderer);	/*	// Keep rendering until an "End condition"*/
}
