#include <stdio.h>
#include <iostream>
#include <vector>
#include <math.h>
#include <fstream>
using namespace std;

void cuboid(vector<float> mat, float l, float b, float h, ofstream &file){
    //float a,b,c;
    //(mat[0] + l/2),(mat[1] + b/2),(mat[2] + h/2)

         //FRONT
    file << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //+++

         << (mat[0] + l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f <<" "
         << 1.0f <<" "<< 0.0f <<'\n' //+-+

         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f <<" "
         << 0.0f <<" "<< 1.0f <<'\n' //-++

         << (mat[0] + l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f << " "
         << 1.0f <<" "<< 0.0f <<'\n' //+-+

         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f << " "
         << 0.0f <<" "<< 1.0f <<'\n' //-++

         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f << " "
         << 0.0f <<" "<< 0.0f <<'\n' //--+

         //UP
         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //+++
         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 1.0f <<'\n' //-++
         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f <<'\n' //-+-

         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //+++
         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 0.0f <<'\n' //++-
         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f <<'\n' //-+-

         //RIGHT
         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //+++
         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 1.0f <<" "<< 0.0f <<'\n' //++-
         << (mat[0] + l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 0.0f <<" "<< 1.0f <<'\n' //+-+

         << (mat[0] + l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] - h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 0.0f <<" "<< 0.0f <<'\n' //+--
         << (mat[0] + l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 0.0f <<" "<< 1.0f <<'\n' //+-+
         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 1.0f <<" "<< 0.0f <<'\n' //++-

         //LEFT
         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] - h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f <<'\n'//---
         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 1.0f <<'\n' //--+
         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //-++

         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] - h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f <<'\n'//---
         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 0.0f <<'\n' //-+-
         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] + h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //-++

         //DOWN
         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f <<'\n'//---
         << (mat[0] + l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 0.0f <<'\n' //+--
         << (mat[0] + l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //+-+

         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f <<'\n'//---
         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 1.0f <<'\n' //--+
         << (mat[0] + l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] + h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //+-+

         //BACK
         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 0.0f <<" "<< 0.0f <<'\n'//---
         << (mat[0] - l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 0.0f <<" "<< 1.0f <<'\n' //-+-
         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 1.0f <<" "<< 1.0f <<'\n' //++-
         
         << (mat[0] - l/2) <<" "<< (mat[1] - b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 0.0f <<" "<< 0.0f <<'\n'//---
         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 1.0f <<" "<< 0.0f <<'\n' //+--
         << (mat[0] + l/2) <<" "<< (mat[1] + b/2) <<" "<< (mat[2] - h/2)<< " "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 1.0f <<" "<< 1.0f ; //++-
}
void cylinder(vector<float> center, float height, float radius, ofstream &file){
    float res = 5; // set resolution
    float res_rad = (3.14/180)*res;
    for(int i = 0; i < 360/res; i++){
	float 
	a1 = 0,
	a2 = - height,
	a3 = 0,
	b1 = radius*cos((i+1)*res_rad) - radius*cos(i*res_rad),
	b2 = height,
	b3 = radius*sin(i*res_rad) - radius*sin(i*res_rad),
	n1 = a2*b3 - b2*a3,
	n2 = -(a1*b3 - b1*a3),
	n3 = a1*b2 - b1*a2,
	mag = sqrt(n1*n1 + n2*n2 + n3*n3);
	n1 = n1/mag;
	n2 = n2/mag;
	n3 = n3/mag;

        file << center[0] + radius*cos(i*res_rad) <<" "<< center[1] <<" "<< center[2] + radius*sin(i*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << -1.0f << '\n'
             << center[0] + radius*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + radius*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << -1.0f <<'\n'
             << center[0] + radius*cos(i*res_rad) <<" "<< center[1] + height <<" "<< center[2] + radius*sin(i*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << -1.0f <<'\n'

             << center[0] + radius*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + radius*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << -1.0f <<'\n'
             << center[0] + radius*cos(i*res_rad) <<" "<< center[1] + height <<" "<< center[2] +radius*sin(i*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << -1.0f <<'\n'
             << center[0] + radius*cos((i+1)*res_rad) <<" "<< center[1] + height <<" "<< center[2] + radius*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << -1.0f <<'\n';
    }
}
void circle(vector<float> center,float r1, float r2, ofstream &file){
    float res = 5; // set resolution
    float res_rad = (3.14/180)*res;

    for(int i = 0; i < 360/res; i++){
        file << center[0] + r1*cos(i*res_rad) <<" "<< center[1] <<" "<< center[2] + r1*sin(i*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f << " "
	     << -1.0f << -1.0f <<'\n'
             << center[0] + r1*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + r1*sin((i+1)*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << -1.0f <<'\n'
             << center[0] + r2*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + r2*sin((i+1)*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << -1.0f <<'\n'

             << center[0] + r2*cos(i*res_rad) <<" "<< center[1] <<" "<< center[2] + r2*sin(i*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << -1.0f <<'\n'
             << center[0] + r2*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + r2*sin((i+1)*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << -1.0f <<'\n'
             << center[0] + r1*cos(i*res_rad) <<" "<< center[1] <<" "<< center[2] + r1*sin(i*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << -1.0f <<'\n';
    }
}

void hemisphere( vector<float> center, float r, ofstream &file){
    float res = 5; // set radial resolution for hemisphere
    float v_res = 0.1; // set vertical resolution
    float res_rad = (3.14/180)*res; // radial resolution in radians

    float sphere_r = r;
    for(float j = center[1] ; j >= center[1] - sphere_r + v_res; j = j - v_res){
        float r_ =  sqrt(sphere_r*sphere_r - (center[1]- j + v_res)*(center[1]- j + v_res));
        for(int i = 0 ; i < 360/res; i++){
            float
            a1 = r*cos(i*res_rad) - r*cos((i+1)*res_rad),
            a2 = 0,
            a3 = r*sin(i*res_rad) - r*sin((i+1)*res_rad),   
            b1 = r_*cos((i)*res_rad) - r*cos(i*res_rad),
            b2 = -v_res, 
            b3 = r_*sin((i)*res_rad) - r*sin(i*res_rad),
            n1 = a2*b3 - b2*a3,
            n2 = -(a1*b3 - b1*a3),
            n3 = a1*b2 - b1*a2,
            mag = sqrt(n1*n1 + n2*n2 + n3*n3);
            n1 = n1/mag,
            n2 = n2/mag,
            n3 = n3/mag; 
            file << center[0] + r*cos(i*res_rad)     <<" "<< j         <<" "<< center[2] + r*sin(i*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << -1.0f <<'\n'
                 << center[0] + r*cos((i+1)*res_rad) <<" "<< j         <<" "<< center[2] + r*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << -1.0f <<'\n'
                 << center[0] + r_*cos((i)*res_rad)  <<" "<< j - v_res <<" "<< center[2] + r_*sin((i)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << -1.0f <<'\n'

                 << center[0] + r_*cos((i)*res_rad)  <<" "<< j - v_res <<" "<< center[2] + r_*sin((i)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << -1.0f <<'\n'
                 << center[0] + r_*cos((i+1)*res_rad)<<" "<< j - v_res <<" "<< center[2] + r_*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << -1.0f <<'\n'
                 << center[0] + r*cos((i+1)*res_rad) <<" "<< j         <<" "<< center[2] + r*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << -1.0f <<'\n';
        }
        r = r_;
    }
    


}
int main(){
    ofstream file;
    file.open("mesh.txt");

    //id = 0
    
    vector<float> flr;
    flr.push_back(0);
    flr.push_back(-76);
    flr.push_back(0);
    cuboid(flr, 100, 1, 100, file);
    file <<'\n';
    
    //id = 36

    vector<float> mat;
    mat.push_back(0);
    mat.push_back(0);
    mat.push_back(0);
    cuboid(mat, 75, 1, 75, file);
    file <<'\n';

    vector<float> mat1;
    mat1.push_back(36.5);
    mat1.push_back(-38);
    mat1.push_back(36.5);
    cuboid(mat1, 1, 75, 1, file);
    file <<'\n';

    vector<float> mat2;
    mat2.push_back(-36.5);
    mat2.push_back(-38);
    mat2.push_back(36.5);
    cuboid(mat2, 1, 75, 1, file);
    file <<'\n';

    vector<float> mat3;
    mat3.push_back(36.5);
    mat3.push_back(-38);
    mat3.push_back(-36.5);
    cuboid(mat3, 1, 75, 1, file);
    file <<'\n';

    vector<float> mat4;
    mat4.push_back(-36.5);
    mat4.push_back(-38);
    mat4.push_back(-36.5);
    cuboid(mat4, 1, 75, 1, file);
    file <<'\n';

    // id = 216

    vector<float> o;
    o.push_back(0);
    o.push_back(0);
    o.push_back(0);
    cylinder(o, 1, 10, file);

    vector<float> o_;
    o_.push_back(0);
    o_.push_back(1);
    o_.push_back(0);
    circle(o_, 0, 10, file); 

    //id = 1080

    vector<float> w1;
    w1.push_back(-9.19);
    w1.push_back(1);
    w1.push_back(-9.19);
    cylinder(w1, 5, 2, file);
    circle(w1, 0, 2, file);
	
    vector<float> w1_;
    w1_.push_back(-9.19);
    w1_.push_back(6);
    w1_.push_back(-9.19);
    circle(w1_, 0, 2, file);

    //id = 2376

    vector<float> w2;
    w2.push_back(9.19);
    w2.push_back(1);
    w2.push_back(-9.19);
    cylinder(w2, 5, 2, file);
    circle(w2, 0, 2, file);
	
    vector<float> w2_;
    w2_.push_back(9.19);
    w2_.push_back(6);
    w2_.push_back(-9.19);
    circle(w2_, 0, 2, file);

    //id = 3672

    vector<float> w3;
    w3.push_back(-9.19);
    w3.push_back(1);
    w3.push_back(9.19);
    cylinder(w3, 5, 2, file);
    circle(w3, 0, 2, file);
	
    vector<float> w3_;
    w3_.push_back(-9.19);
    w3_.push_back(6);
    w3_.push_back(9.19);
    circle(w3_, 0, 2, file);

    //id = 4968

    vector<float> w4;
    w4.push_back(9.19);
    w4.push_back(1);
    w4.push_back(9.19);
    cylinder(w4, 5, 2, file);
    circle(w4, 0, 2, file);
	
    vector<float> w4_;
    w4_.push_back(9.19);
    w4_.push_back(6);
    w4_.push_back(9.19);
    circle(w4_, 0, 2, file);
	
    //id = 6264

    vector<float> c1;
    c1.push_back(9.19);
    c1.push_back(0);
    c1.push_back(9.19);
    cylinder(c1, 10, 3, file);
    cylinder(c1, 10, 2, file);

    vector<float> c1_;
    c1_.push_back(9.19);
    c1_.push_back(10);
    c1_.push_back(9.19);
    circle(c1_, 2, 3, file);

    //id = 7560

    vector<float> c2;
    c2.push_back(-9.19);
    c2.push_back(0);
    c2.push_back(9.19);
    cylinder(c2, 10, 3, file);
    cylinder(c2, 10, 2, file);

    vector<float> c2_;
    c2_.push_back(-9.19);
    c2_.push_back(10);
    c2_.push_back(9.19);
    circle(c2_, 2, 3, file);

    //id = 8856

    vector<float> c3;

    c3.push_back(9.19);
    c3.push_back(0);
    c3.push_back(-9.19);
    cylinder(c3, 10, 3, file);
    cylinder(c3, 10, 2, file);

    vector<float> c3_;

    c3_.push_back(9.19);
    c3_.push_back(10);
    c3_.push_back(-9.19);
    circle(c3_, 2, 3, file);

    //id = 10152

    vector<float> c4;
    c4.push_back(-9.19);
    c4.push_back(0);
    c4.push_back(-9.19);
    cylinder(c4, 10, 3, file);
    cylinder(c4, 10, 2, file);

    vector<float> c4_;
    c4_.push_back(-9.19);
    c4_.push_back(10);
    c4_.push_back(-9.19);
    circle(c4_, 2, 3, file);

    //id = 11448

    vector<float> h_;
    h_.push_back(0);
    h_.push_back(6);
    h_.push_back(0);
    hemisphere(h_, 5, file);
    hemisphere(h_, 4, file);
    circle(h_, 4, 5, file);

    file.close();
};
