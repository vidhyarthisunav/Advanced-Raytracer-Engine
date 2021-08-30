#include "ui.h"
#include "render.h"
#include "gwindow.h"
#include "uiConstants.h"
#include "camera.h"
#include <iostream>
#include "glm/glm.hpp"
#include <math.h>

using namespace std;

UI::UI(Renderer *renderer, gWindow *window)
{
  _quit = false;
  attach(renderer);
  attach(window);

  lastx = lasty = -1.0;
}

void UI::attach(Renderer *renderer)
{
   this->renderer = renderer;
}

void UI::attach(gWindow *window)
{
   this->gwindow = window;
}

int UI::render()
{
   
   bool r = renderer->update();
   return r? renderer->render() : r;
}

void UI::handleKeys(int key, float x, float y )
{
   
   switch (key)
   {
      case CHARDEF(Q):
      case KEYDEF(ESCAPE):
            _quit = true;
            break;
      case KEYDEF(LEFT):
            break;
      case KEYDEF(RIGHT):
            break;
      case KEYDEF(UP):
      {
            glm::vec3 pos = this->renderer->camera.pos;
            float rate = -10; // set rate (units per click)
	    float dx = ((rate/(sqrt(pos[0]*pos[0] + pos[1]*pos[1] + pos[2]*pos[2])))+1)*pos[0]; 
            float dy = ((rate/(sqrt(pos[0]*pos[0] + pos[1]*pos[1] + pos[2]*pos[2])))+1)*pos[1];
            float dz = ((rate/(sqrt(pos[0]*pos[0] + pos[1]*pos[1] + pos[2]*pos[2])))+1)*pos[2];
            this->renderer->camera.position(dx,dy,dz, true);
            break;
      }
      
      case KEYDEF(DOWN):
      {
	    float rate = 10; // set rate (units per click)
            glm::vec3 pos = this->renderer->camera.pos;
	    float dx = ((rate/(sqrt(pos[0]*pos[0] + pos[1]*pos[1] + pos[2]*pos[2])))+1)*pos[0]; 
            float dy = ((rate/(sqrt(pos[0]*pos[0] + pos[1]*pos[1] + pos[2]*pos[2])))+1)*pos[1];
            float dz = ((rate/(sqrt(pos[0]*pos[0] + pos[1]*pos[1] + pos[2]*pos[2])))+1)*pos[2];
            this->renderer->camera.position(dx,dy,dz, true);
            break;
      }
   }
}
float q,w,e,r;
void UI::handleMouseDown(int button, float x, float y )
{  cout << "down" << x << " "<< y <<'\n';
lastx = x; lasty = y;
   //this->renderer->camera.position(0.0,0.0,0.0, false);
   if(button != 0) return;
}

void UI::handleMouseUp(int button, float x, float y )
{
   cout << "up" << x << " "<< y <<'\n';
   lastx = x; lasty = y;
  // this->renderer->camera.position(0.0,0.0,0.0, false);
   if(button != 0) return;
}


void UI::handleMouseMotion(float x, float y)
{	cout << "from points : " << x << " "<< y <<'\n';
	float rate = 1000; // set rate (units per click)
	float delta_x = (lastx - x)/1000, delta_y = (lasty - y)/1000;
  	glm::vec3 pos = this->renderer->camera.pos;
	
	//cout << "camera pos : " << pos[0] <<" "<< pos[1]<<" "<<pos[2]  <<'\n';	

        float theta = acos(pos[0]/sqrt(pos[0]*pos[0] + pos[2]*pos[2]));  
	
	//cout << "theta : " << theta/(2*3.14)*360 <<'\n';
	
	
	// T1, y is same, x and z calculated

	float dx1 = pos[0]*cos(theta) + pos[2]*sin(theta);
        float dy1 = pos[1];
	float dz1 = -pos[0]*sin(theta) + pos[2]*cos(theta);
	cout << "T1 : " << dx1<<" " << dy1<<" "<< dz1 << '\n';

	// T2, x is same, y and z calculated

	float dx2 = dx1*cos(delta_y*2*3.13) - dy1*sin(delta_y*2*3.13);
	float dy2 = dx1*sin(delta_y*2*3.13) + dy1*cos(delta_y*2*3.13);
        float dz2 = dz1;
	//cout << "T2 : " << dx2<<" " << dy2<<" "<< dz2 << '\n';

	// T3, y is same, x and z calculated
	
	float dx3 = dx2*cos(-theta) + dz2*sin(-theta);
	float dy3 = dy2;
	float dz3 = -dx2*sin(-theta) + dz2*cos(-theta);
	//cout << "T3 : " << dx3<<" " << dy3<<" "<< dz3 << '\n';

       // this->renderer->camera.position(dx3,dy3,dz3, true);
        float dxf = dx3*cos(delta_x*2*3.14) - dz3*sin(delta_x*2*3.14);
        float dzf = dz3*cos(delta_x*2*3.14) + dx3*sin(delta_x*2*3.14);
        this->renderer->camera.position(dxf,dy3,dzf, true);
        lastx = x; lasty = y;
}

void UI::handleResize(int width, int height)
{
    renderer->resize(width, height);
}
