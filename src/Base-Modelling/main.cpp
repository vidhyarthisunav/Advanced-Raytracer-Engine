#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <limits>
#include <cmath>

#include <fstream>
#include <vector>
#include <omp.h>
#include "geometry.h"
#include "GL/glew.h"
#include <GLFW/glfw3.h>

using namespace std;

#define QUIT(m,v)      { fprintf(stderr, "%s:%s\n", m, v); exit(1); }

static void error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

class OpenGLdraw {
public:
   void init(int W, int H) {
      unsigned int texture;
      glGenTextures(1, &texture);
      glBindTexture(GL_TEXTURE_2D, texture);
  
      width = W; height = H;
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, W, H, 0,
             GL_RGB, GL_UNSIGNED_BYTE, NULL);
      // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);  
      glGenFramebuffers(1, &fbo);
      glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
      glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

      glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
   }

   void draw(GLubyte *image, GLuint W=0, GLuint H=0, int atx=0, int aty=0) {
      if(H == 0) H = height;
      if(W == 0) W = width;
      glTexSubImage2D(GL_TEXTURE_2D, 0, atx, aty, W, H, GL_RGB, GL_UNSIGNED_BYTE, image);

      glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
      glBlitFramebuffer(0, 0, W, H, atx, aty, W, H,
                     GL_COLOR_BUFFER_BIT, GL_NEAREST);
      glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);

   }
private:
	int width, height;
	GLuint fbo;
};

class Material{
    public : string name;
    public : Vec4f albedo;
    public : Vec3f diffuse_color;
    public : float specular_exponent;
    public : float refractive_index;
    Material(const float &r, string name, const Vec4f &a, const Vec3f &color, const float &spec) : refractive_index(r), name(name), albedo(a), diffuse_color(color), specular_exponent(spec) {}
    Material() : albedo(1,0,0,0), diffuse_color(), specular_exponent() {}
    
};

Vec3f refract(const Vec3f &I, const Vec3f &N, const float &refractive_index) { // Snell's law
    float cosi = - std::max(-1.f, std::min(1.f, I*N));
    float etai = 1, etat = refractive_index;
    Vec3f n = N;
    if (cosi < 0) { // if the ray is inside the object, swap the indices and invert the normal to get the correct result
    cosi = -cosi;
        std::swap(etai, etat); n = -N;
    }
    float eta = etai / etat;
    float k = 1 - eta*eta*(1 - cosi*cosi);
    return k < 0 ? Vec3f(0,0,0) : I*eta + n*(eta * cosi - sqrtf(k));
}

Vec3f reflect(const Vec3f &I, const Vec3f &N) {
    return I - N*2.f*(I*N);
}

class Object{
    public : 
        virtual bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &point, Vec3f &N) const = 0;
        virtual Material return_material() = 0;
};

class Light {
    public : Vec3f position;
    public : Vec3f colour;
    public : float intensity;
    public : bool isDiffused;
    public : Light(const Vec3f &p, const Vec3f &c, const float &i, const bool &d) : position(p), colour(c), intensity(i), isDiffused(d) {}
};

float find_dist(Vec3f a, Vec3f b){
    float dist = sqrt((a[0]-b[0])*(a[0]-b[0]) + (a[1]-b[1])*(a[1]-b[1]) + (a[2]-b[2])*(a[2]-b[2]));
    return dist;
}
class Bowl : public Object{
    
    Vec3f center;
    float radius;
    Material material;

    public :  Bowl(const Vec3f &c, const float &r, Material &material) : center(c), radius(r), material(material) {}

    Material return_material(){
        return material;
    }
    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &point, Vec3f &N) const {
        
        float a = dir[0]*dir[0] + dir[1]*dir[1] + dir[2]*dir[2];
        float b = 2*(dir[0]*orig[0] + dir[1]*(orig[1]-center[1]) + dir[2]*orig[2]);
        float c = orig[0]*orig[0] + (orig[1] - center[1])*(orig[1] - center[1]) + orig[2]*orig[2]- radius*radius;
       
        if(b*b >= 4*a*c){
            float D = sqrt(b*b - 4*a*c);
            float t1 = (-b + D)/(2*a);
            float t2 = (-b - D)/(2*a);
            Vec3f p1 = Vec3f(t1*dir[0] + orig[0], t1*dir[1] + orig[1],t1*dir[2] + orig[2]);
            Vec3f p2 = Vec3f(t2*dir[0] + orig[0], t2*dir[1] + orig[1],t2*dir[2] + orig[2]);
            float d1 = find_dist(p1, orig);
            float d2 = find_dist(p2,orig);
            if(t1 > 0 && t2 > 0){
                if((center[1] - radius < p1[1] && p1[1] < center[1])  && (center[1] - radius < p2[1] &&  p2[1] < center[1])){
                    t0 = min(d1,d2);
                    if(t0 == d1){
                        N = p1 - center;
                        point = p1;
                    } else{
                        N = p2 - center;
                        point = p2;
                    }
                    return true;
                }
                else if((center[1] - radius < p1[1] && p1[1] < center[1])){
                    t0 = d1;
                    N = p1 - center;
                    point = p1;
                    return true;
                }
                else if((center[1] - radius < t2*dir[1] + orig[1] &&  t2*dir[1] + orig[1] < center[1])){
                    t0 = d2;
                    N = p2 - center;
                    point = p2;
                    return true;
                }
            }
            else if(t1 > 0 && (center[1] - radius < t1*dir[1] + orig[1] && t1*dir[1] + orig[1] < center[1])){
                t0 = d1;
                N = p1 - center;
                point = p1;
                return true;
            }
            else if(t2 > 0 && (center[1] - radius < t2*dir[1] + orig[1] &&  t2*dir[1] + orig[1] < center[1])){
                t0 = d2;
                N = p2 - center;
                point = p2;
                return true;
            }
        }
        return false;
    }
};

class Plane{
    public : virtual bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &N, Vec3f &point, Vec3f center) const = 0;
};

class Planex : public Plane{
    float x, y1, y2, z1, z2;

    public : Planex(const float &x, const float &y1, const float &y2, const float &z1, const float &z2) : x(x), y1(y1), y2(y2), z1(z1), z2(z2) {}

    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &N, Vec3f &point, Vec3f center) const {

        float t = (x - orig[0])/dir[0];
        if(t < 0) return false;

        float intersect_z = t*dir[2] + orig[2];
        float intersect_y = t*dir[1] + orig[1];
        if(z1 < intersect_z && intersect_z < z2 && y1 < intersect_y && intersect_y < y2){
            point = Vec3f(x, intersect_y, intersect_z);
            t0 = find_dist(point, orig);
            N = Vec3f(x - center[0], 0, 0);
            return true;
        }
        return false;
    }
};

class Planey : public Plane{
    float y, x1, x2, z1, z2;

    public : Planey(const float &y, const float &x1, const float &x2, const float &z1, const float &z2) : y(y), x1(x1), x2(x2), z1(z1), z2(z2) {}

    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &N, Vec3f &point, Vec3f center) const {

        float t = (y-orig[1])/dir[1];
        if(t < 0) return false;
        float intersect_x = t*dir[0] + orig[0];
        float intersect_z = t*dir[2] + orig[2];
        if(x1 < intersect_x && intersect_x< x2 && z1 < intersect_z && intersect_z < z2){
            point = Vec3f(intersect_x, y, intersect_z);
            t0 = find_dist(point, orig);
            N = Vec3f(0, y - center[1], 0);
            return true;
        }
        return false;
    }
};

class Planez : public Plane{

    float z, x1, x2, y1, y2;

    public : Planez(const float &z, const float &x1, const float &x2, const float &y1, const float &y2) : z(z), x1(x1), x2(x2), y1(y1), y2(y2) {}

    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &N, Vec3f &point, Vec3f center) const {

        float t = (z-orig[2])/dir[2];
        if(t<0) return false;
        float intersect_x = t*dir[0] + orig[0];
        float intersect_y = t*dir[1] + orig[1];
        
        if(x1 < intersect_x && intersect_x< x2 && y1 < intersect_y && intersect_y < y2){
            point = Vec3f(intersect_x, intersect_y, z);
            
            t0 =  find_dist(point, orig);
            N = Vec3f(0, 0, z - center[2]);
            return true;
        }
        return false;
    }
};

class Cuboid : public Object{

    float x1, x2, y1, y2, z1, z2;
    Material material;
    Vec3f center;
    vector<Plane*> planes;
    public : Cuboid(const float &x1, const float &x2, const float &y1, const float &y2, const float &z1, const float &z2, Material &material) : x1(x1), x2(x2), y1(y1), y2(y2), z1(z1), z2(z2), material(material) {
        center = Vec3f((x1+x2)/2, (y1+y2)/2, (z1+z2)/2);
        Plane* z1p = new Planez(z1, x1, x2, y1, y2);
        planes.push_back(z1p);
        Plane* z2p = new Planez(z2, x1, x2, y1, y2);
        planes.push_back(z2p);
        Plane* x1p = new Planex(x1, y1, y2, z1, z2);
        planes.push_back(x1p);
        Plane* x2p = new Planex(x2, y1, y2, z1, z2);
        planes.push_back(x2p);
        Plane* y1p = new Planey(y1, x1, x2, z1, z2);
        planes.push_back(y1p);
        Plane* y2p = new Planey(y2, x1, x2, z1, z2);
        planes.push_back(y2p);  
    }

    Material return_material(){
        return material;
    }

    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &point, Vec3f &N) const {              

        float dist = numeric_limits<float>::max();
        Vec3f normal, temp_point;
        for(int i = 0; i < planes.size() ; i++){
            float dist_temp;
            if(planes[i]->ray_intersect(orig,dir,dist_temp, normal, temp_point, center) && dist_temp < dist){
                point = temp_point;
                N = normal;
                dist = dist_temp;
            }
        }
        t0 = dist;

        if (dist<1000){
            return true;
        }
        return false;
    }
};

class Circular{
    public : virtual bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &N, Vec3f &point) const = 0;
};

class Circle : public Circular{
    Vec3f center;
    float r1, r2;

    public : Circle(const Vec3f &center, const float &r1, const float &r2) : center(center), r1(r1), r2(r2){}

    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &N, Vec3f &point) const {
        
        float t = (center[1] - orig[1])/dir[1];
        if(t < 0) return false;
        float intersect_x = t*dir[0] + orig[0];
        float intersect_z = t*dir[2] + orig[2];
        if(r1*r1 <= (intersect_x - center[0])*(intersect_x - center[0]) + (intersect_z - center[2])*(intersect_z - center[2]) && (intersect_x - center[0])*(intersect_x - center[0]) + (intersect_z - center[2])*(intersect_z - center[2]) <= r2*r2){
            point = Vec3f(intersect_x, center[1], intersect_z);
            N = Vec3f(0, center[1], 0);
            t0 = find_dist(point, orig);
            return true;
        }
        return false;
    }
};

class Cylinder : public Circular{

    Vec3f center;
    float radius, height;

    public : Cylinder(const Vec3f &c, const float &r, const float &h) : center(c), radius(r), height(h){}

    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &N, Vec3f &point) const{
        
        Vec3f s_center = orig - center ;
        float b = 2*(dir[0]*s_center[0] + dir[2]*s_center[2]);
        float a = dir[0]*dir[0] + dir[2]*dir[2];
        float c = s_center[0]*s_center[0] + s_center[2]*s_center[2] - radius*radius;
        if(b*b >= 4*a*c){
            float D = sqrt(b*b - 4*a*c);
            float t1 = (-b + D)/(2*a);
            float t2 = (-b - D)/(2*a);
            float y1 = t1*dir[1] + orig[1];
            float y2 = t2*dir[1] + orig[1];
            Vec3f p1 = Vec3f(t1*dir[0] + orig[0], t1*dir[1] + orig[1], t1*dir[2] + orig[2]);
            Vec3f p2 = Vec3f(t2*dir[0] + orig[0], t2*dir[1] + orig[1], t2*dir[2] + orig[2]);
            float d1 = find_dist(p1, orig);
            float d2 = find_dist(p2, orig);
            if( t1 > 0 && t2 > 0 && (center[1] <= y1 && y1 <= (center[1] + height))  && ((center[1] <=  y2) &&  (y2 <= (center[1] + height)))){
                t0 = min(d1,d2);
                if( t0 == d1){
                    N = Vec3f(t1*dir[0] + orig[0]-center[0], 0, t1*dir[2] + orig[2]-center[2]); 
                    point = p1;
                } else {
                    N = Vec3f(t2*dir[0] + orig[0]-center[0], 0, t2*dir[2] + orig[2]-center[2]); 
                    point = p2;
                }
                return true;
            }
            else if(t2 > 0 && (center[1] <=  y2) &&  (y2 <= (center[1] + height)) ){ 
                t0 = d2;
                N = Vec3f(p2[0], 0, p2[2]);
                point = p2;
                return true;
            }
            else if(t1 > 0 &&(center[1] <= y1 && y1 <= (center[1] + height))){
                t0 = find_dist(Vec3f(t1*dir[0] + orig[0], t1*dir[1] + orig[1], t1*dir[2] + orig[2]), orig);
                N = Vec3f(p1[0], 0, p1[2]);
                point = p1;
                return true;
            }
        }
        return false;
    }
};


class Glass : public Object{

    Vec3f center;
    float radius, height, thickness;
    Material material;
    vector<Circular*> planes;
    public : Glass(const Vec3f &c, const float &r, const float &h, const float &thickness, Material &material) : center(c), radius(r), height(h), thickness(thickness), material(material) {
        Circular* c_out = new Cylinder(center, radius, height);
        planes.push_back(c_out);
        Circular* c_in = new Cylinder(center + Vec3f(0,thickness,0), radius - thickness, height - thickness);
        planes.push_back(c_in);
        Circular* bottom_1 = new Circle(center, 0, radius);
        planes.push_back(bottom_1);
        Circular* bottom_2 = new Circle(Vec3f(center[0], center[1] + thickness, center[2]), 0 ,radius - thickness);
        planes.push_back(bottom_2);
        Circular* rim = new Circle(Vec3f(center[0], center[1] + height, center[2]), radius - thickness, radius);
        planes.push_back(rim);
    }

    Material return_material(){
        return material;
    }

    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &point, Vec3f &N) const{

        float dist = numeric_limits<float>::max();
        Vec3f normal, temp_point;
        for(int i = 0; i < planes.size() ; i++){
            float dist_temp;
            if(planes[i]->ray_intersect(orig,dir,dist_temp, normal, temp_point) && dist_temp < dist){
                point = temp_point;
                N = normal;
                dist = dist_temp;
            }
        }
        t0 = dist;

        if (dist<1000){
            return true;
        }
        return false;
    }
};

class Plate : public Object{

    Vec3f center;
    float radius, height;
    Material material;

    public : Plate(const Vec3f &c, const float &r, const float &h, Material &material) : center(c), radius(r), height(h), material(material){}

    Material return_material(){
        return material;
    }

    bool ray_intersect(const Vec3f &orig, const Vec3f &dir, float &t0, Vec3f &point, Vec3f &N) const{
     
     vector<Circular*> planes;

        Circular* c = new Cylinder(center, radius, height);
        planes.push_back(c);
        Circular* bottom = new Circle(center, 0 ,radius);
        planes.push_back(bottom);
        Circular* top = new Circle(Vec3f(center[0], center[1] + height, center[2]), 0, radius);
        planes.push_back(top);

        float dist = numeric_limits<float>::max();
        Vec3f normal, temp_point;
        for(int i = 0; i < planes.size() ; i++){
            float dist_temp;
            if(planes[i]->ray_intersect(orig,dir,dist_temp, N, point) && dist_temp < dist){
                temp_point = point;
                normal = N;
                dist = dist_temp;
            }
        }
        N = normal;
        point = temp_point;
        t0 = dist;

        if (dist<1000){
            return true;
        }
        return false;
    }
};

bool scene_intersect_lights(const Vec3f &orig, const Vec3f &dir, vector<Object*> &table){

    float dist = numeric_limits<float>::max();
    float dist_temp; 
    Vec3f normal, temp_point;
    for(int i = 0; i < table.size() ; i++){
        
        if(table[i]->ray_intersect(orig, dir, dist_temp, temp_point, normal)){
            return true;
        }
    }
    return false;
}

bool scene_intersect(const Vec3f &orig, const Vec3f &dir, vector<Object*> &table,Vec3f &point, Vec3f &hit, Vec3f &N, Material &material){

    float dist = numeric_limits<float>::max();
    for(int i = 0; i < table.size() ; i++){
        float dist_temp;
        Vec3f normal, temp_point;
        if(table[i]->ray_intersect(orig, dir, dist_temp, temp_point, normal)){
            if(dist_temp < dist){
                dist = dist_temp;
                hit = orig + dir*dist;
                N = normal;
                point = temp_point;
                material = table[i]->return_material();
            }
        }
    }
    if(dist < 1000)
        return true;
    return false;
}

Vec3f cast_ray(const Vec3f &orig, const Vec3f &dir, vector<Object*> table, const vector<Light> &lights, size_t depth=0) {
    Vec3f point, N, hit;
    Material material;
    float sphere_dist = numeric_limits<float>::max();

    if (depth > 4 || !scene_intersect(orig, dir, table, point, hit, N, material)) {
        return Vec3f(0, 0, 0); //background colour
    } 
    N.normalize();
    Vec3f ty =reflect(dir, N);

    //---REFRACTION STARTS---
    Vec3f refract_dir = refract(dir, N, material.refractive_index).normalize();
    Vec3f refract_orig = refract_dir*N < 0 ? point - N*1e-3 : point + N*1e-3;
    Vec3f refract_color = cast_ray(refract_orig, refract_dir, table, lights, depth + 1);
    //---REFRACTION ENDS---

    //---REFLECTION STARTS---
    Vec3f reflect_dir = reflect(dir, N).normalize();
    Vec3f reflect_orig = reflect_dir*N < 0 ? point - N*1e-3 : point + N*1e-3; // offset the original point to avoid occlusion by the object itself
    Vec3f reflect_color = cast_ray(reflect_orig, reflect_dir, table, lights, depth + 1);
    //---REFLECTION ENDS---

    float diffuse_light_intensity = 0.25, specular_light_intensity = 0;
    Vec3f diffuse_colour = Vec3f(0,0,0);
    for (size_t i=0; i<lights.size(); i++) {

        Vec3f pos = lights[i].position; 
        Vec3f light_dir = (lights[i].position - point).normalize();

        if(lights[i].isDiffused) {//diffused lighting
            light_dir  = (pos).normalize();}
        
        else{ //spectral lighting (AREA LIGHTS)
            light_dir  = (lights[i].position - point).normalize();}

        //---SHADOW START---
        Vec3f orig_s = light_dir*N < 0 ? point - N*1e-3 : point + N*1e-3;
        if(scene_intersect_lights(orig_s, light_dir, table)){
           continue;
          // Comment the above line to turn the shadows off
        }
        //---SHADOW END---
      

        N.normalize();
        float current_light_diffuse_intensity = lights[i].intensity *max(0.f,light_dir*N);
        diffuse_light_intensity  += current_light_diffuse_intensity;
        diffuse_colour = diffuse_colour + lights[i].colour;
        specular_light_intensity += powf(std::max(0.f, -reflect(-light_dir, N)*dir), material.specular_exponent)*lights[i].intensity;
    }
    
    return material.diffuse_color*diffuse_light_intensity+diffuse_colour + reflect_color*material.albedo[2] + refract_color*material.albedo[3]  ;//+ Vec3f(1., 1., 1.)*specular_light_intensity * material.albedo[1] ;//
}

void render(const vector<Object*> table, const vector<Light> &lights) {

    const int width    = 1024;
    const int height   = 768;
    vector<Vec3f> framebuffer(width*height);   
    float fov = 1; //set field of view

    
    for (size_t j = 0; j<height; j++) {
        for (size_t i = 0; i<width; i++) {
            float x =  (2*(i + 0.5)/(float)width  - 1)*tan(fov/2.);//*width/(float)height;
            float y = -(2*(j + 0.5)/(float)height - 1)*tan(fov/2.)-2.25;
            Vec3f dir = Vec3f(x, y, -1).normalize();
            Vec3f pixel = cast_ray(Vec3f(0,600,300), dir, table, lights);// set camera position
            framebuffer[i+j*width] = pixel;
        }
    }       
    
    //---RENDERING USING GLFW---
    int M, m;

    if (!glfwInit())
        QUIT("gWindow_GLFW", "Could not Initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    glfwSetErrorCallback(error_callback);

    bool coreProfile = true;
    if(coreProfile) {
       glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
   #ifdef __APPLE__ 
       glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
   #endif
   }

    GLFWwindow *window = glfwCreateWindow(width, height, "2002COL781_A1", NULL, NULL);
    if (!window) {
        glfwTerminate();
        QUIT("gWindow_GLFW", "Could not create Window");
    }

    glfwMakeContextCurrent(window);

    if ( GLEW_OK != glewInit() ) {
        glfwTerminate();
        QUIT("gWindow_GLFW","glewInit failed");
    }

    glfwSwapInterval(1);

   int width_check, height_check;
   glfwGetFramebufferSize(window, &width_check, &height_check);
   printf("Width = %d, Height = %d\n", width_check, height_check);
   // width -= 5;

   OpenGLdraw opengl;
   opengl.init(width, height);
   GLubyte data[width*height*3];
   while (!glfwWindowShouldClose(window))
   {
      int z = 0;
      for(int i=0; i<width*height; i++){
         for(int j=0; j<3; j++){
            data[z] = (int)(255 * std::max(0.f, std::min(1.f, framebuffer[i][j])));
            z++;
         } 
      }
      // color += 10;
      glClearColor(0.5, 1, 1, 0.0);
      glClear(GL_COLOR_BUFFER_BIT);
      opengl.draw(data, width, height, 0, 0); // Display data (which has 640x480 pixels) Start at 0,0 in window.
      glfwSwapBuffers(window);
      glfwPollEvents();
   }
            
   glfwTerminate();

   //---OUTPUTTING PPM FILE---
    /*ofstream ofs; // save the framebuffer to file
    ofs.open("./out.ppm");
    ofs << "P6\n" << width << " " << height << "\n255\n";
    for (size_t i = 0; i < height*width; ++i) {
        Vec3f &c = framebuffer[i];
        float max = std::max(c[0], std::max(c[1], c[2]));
        if (max>1) c = c*(1./max);
        for (size_t j = 0; j<3; j++) {
            
            ofs << (char)(255 * std::max(0.f, std::min(1.f, framebuffer[i][j])));
        }
    }
    ofs.close();*/
}

int main() {

    Material brightorange(0.1351,"ora",Vec4f(0.6,0.3,0,0),Vec3f(1,0.64,0),0);
    Material gold(0.181, "bow",Vec4f(0.9,0.1,0.2,1),Vec3f(1,0.843,0),2);

    Material wood(1.003,"tab", Vec4f(0.9,0.1,0.2,1),Vec3f(0.647, 0.164, 0.164),0);
    Material plate_silver(0.1351,"pla",Vec4f(1,0.2,0,0),Vec3f(0.753,0.753,0.753),0);
    Material glass_blue(1.003,"gla",Vec4f(0.6,0.3,0,0),Vec3f(0.27,0.2,0.8),0);
    Material glass_white(1.003,"whi",Vec4f(0.6,0.3,0.9,0),Vec3f(1,1,1),0);
    Material glass_lemonyellow(1.003,"yew",Vec4f(0.6,0.3,0,0),Vec3f(1,0.957,0.31),0);
    Material glass_winered(1.003,"red",Vec4f(0.6,0.1,0,0),Vec3f(0.447,0.184,0.216),0);
    
    Material mirror(0,"mir",Vec4f(0.9,0.1,0.2,1),Vec3f(0.753,0.753,0.753),0);
    Material water_mirror(0,"mir",Vec4f(0.9,0.1,0.2,0),Vec3f(0.1,0.1,0.4),0);

    vector<Object*> scene;    

    //---TABLE---

    Object* top = new Cuboid(-32.5, 32.5, -1, 0, -32.5, 32.5, wood);
    scene.push_back(top);
    Object* leg1 = new Cuboid(-30.5, -28.5, -76, -1, 28.5, 30.5, wood);
    scene.push_back(leg1);
    Object* leg2 = new Cuboid(-30.5, -28.5, -76, -1, -30.5, -28.5, wood);
    scene.push_back(leg2);
    Object* leg3 = new Cuboid(28.5, 30.5, -76, -1, 28.5, 30.5, wood);
    scene.push_back(leg3);
    Object* leg4 = new Cuboid(28.5, 30.5, -76, -1, -30.5, -28.5, wood);
    scene.push_back(leg4);
    
    //---CUTLERY---
  
    Object* bowl = new Bowl (Vec3f(0, 6, 0), 5, brightorange);
    scene.push_back(bowl);
    Object* plate = new Plate(Vec3f(0,0,0), 10, 1, plate_silver);
    scene.push_back(plate);
    Object* glass3 = new Glass(Vec3f(9.19,0,9.19), 3, 10, 1, glass_lemonyellow);
    scene.push_back(glass3);
    Object* glass4 = new Glass(Vec3f(-9.19,0,9.19), 3, 10, 1, glass_blue);
    scene.push_back(glass4);
    Object* glass1 = new Glass(Vec3f(9.19,0,-9.19), 3, 10, 1, glass_winered);
    scene.push_back(glass1);
    Object* glass2 = new Glass(Vec3f(-9.19,0,-9.19), 3, 10, 1, glass_white);
    scene.push_back(glass2);

    //---FLOOR---

    Object* plane = new Cuboid(-50, 50, -77, -76, -50, 50, water_mirror);
    scene.push_back(plane);
   
    vector<Light> lights;

    //---DIRECTIONAL LIGHTS---

    lights.push_back(Light(Vec3f(32.5,75,32.5),Vec3f(0,0.05,0.05), 0.2, true));
    lights.push_back(Light(Vec3f(-32.5,75,32.5),Vec3f(0.05,0.05,0), 0.2, true));
    lights.push_back(Light(Vec3f(32.5,75,-32.5),Vec3f(0,0.05,0.05), 0.2, true));
    lights.push_back(Light(Vec3f(-32.5,75,-32.5),Vec3f(0.05,0.05,0),  0.2, true));

    //---AREA LIGHTS---
    lights.push_back(Light(Vec3f(0,10,0),Vec3f(0,0,0), 0.5, false));
    lights.push_back(Light(Vec3f(-1,10,0),Vec3f(0,0,0), 0.5, false));
    lights.push_back(Light(Vec3f(1,10,0),Vec3f(0,0,0), 0.5, false));
    lights.push_back(Light(Vec3f(-1,10,-1),Vec3f(0,0,0), 0.5, false));
    lights.push_back(Light(Vec3f(1,10,-1),Vec3f(0,0,0), 0.5, false));
    lights.push_back(Light(Vec3f(-1,10,1),Vec3f(0,0,0), 0.5, false));
    lights.push_back(Light(Vec3f(1,10,1),Vec3f(0,0,0), 0.5, false));
    lights.push_back(Light(Vec3f(0,10,1),Vec3f(0,0,0), 0.5, false));
    lights.push_back(Light(Vec3f(0,10,-1),Vec3f(0,0,0), 0.5, false));
    
   
    render(scene, lights);
    return 0;
}
/*
int main( int argc, char* args[] )
{
   int M, m;

    if (!glfwInit())
        QUIT("gWindow_GLFW", "Could not Initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    glfwSetErrorCallback(error_callback);

    bool coreProfile = true;
    if(coreProfile) {
       glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__ 
       glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
   }

    GLFWwindow *window = glfwCreateWindow(640, 480, "Simple", NULL, NULL);
    if (!window) {
        glfwTerminate();
        QUIT("gWindow_GLFW", "Could not create Window");
    }

    glfwMakeContextCurrent(window);

    if ( GLEW_OK != glewInit() ) {
        glfwTerminate();
        QUIT("gWindow_GLFW","glewInit failed");
    }

    glfwSwapInterval(1);

   int width, height;
   glfwGetFramebufferSize(window, &width, &height);
   printf("Width = %d, Height = %d\n", width, height);
   // width -= 5;

   OpenGLdraw opengl;
   opengl.init(width, height);
   GLubyte data[1280*1024*3];
   GLubyte color = 10;
   while (!glfwWindowShouldClose(window))
   {
      for(int i=0; i<3*width*height; i++) data[i] = color;
      // color += 10;
      glClearColor(0.5, 1, 1, 0.0);
      glClear(GL_COLOR_BUFFER_BIT);
      opengl.draw(data, 640, 480, 0, 0); // Display data (which has 640x480 pixels) Start at 0,0 in window.
      glfwSwapBuffers(window);
      glfwPollEvents();
   }
            
   glfwTerminate();
   return 0;
}*/