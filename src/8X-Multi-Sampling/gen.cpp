#include <stdio.h>
#include <iostream>
#include <vector>
#include <math.h>
#include <fstream>
using namespace std;

void cuboid(vector<float> leg, float l, float b, float h, ofstream &file, float id){
    //float a,b,c;
    //(leg[0] + l/2),(leg[1] + b/2),(leg[2] + h/2)

         //FRONT
    file << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //+++

         << (leg[0] + l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f <<" "
         << 1.0f <<" "<< 0.0f << " " <<(float)id << '\n' //+-+

         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f <<" "
         << 0.0f <<" "<< 1.0f << " " <<(float)id << '\n' //-++

         << (leg[0] + l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f << " "
         << 1.0f <<" "<< 0.0f << " " <<(float)id << '\n' //+-+

         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f << " "
         << 0.0f <<" "<< 1.0f << " " <<(float)id << '\n' //-++

         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< 1.0f << " "
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n' //--+

         //UP
         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //+++
         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 1.0f << " " <<(float)id << '\n' //-++
         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n' //-+-

         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //+++
         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 0.0f << " " <<(float)id << '\n' //++-
         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n' //-+-

         //RIGHT
         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //+++
         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 1.0f <<" "<< 0.0f << " " <<(float)id << '\n' //++-
         << (leg[0] + l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 0.0f <<" "<< 1.0f << " " <<(float)id << '\n' //+-+

         << (leg[0] + l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] - h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n' //+--
         << (leg[0] + l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 0.0f <<" "<< 1.0f << " " <<(float)id << '\n' //+-+
         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << 1.0f <<" "<< 0.0f <<" "<< 0.0f << " " 
         << 1.0f <<" "<< 0.0f << " " <<(float)id << '\n' //++-

         //LEFT
         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] - h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n'//---
         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 1.0f << " " <<(float)id << '\n' //--+
         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //-++

         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] - h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n'//---
         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 0.0f << " " <<(float)id << '\n' //-+-
         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] + h/2) <<" "
         << -1.0f <<" "<< 0.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //-++

         //DOWN
         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n'//---
         << (leg[0] + l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 0.0f << " " <<(float)id << '\n' //+--
         << (leg[0] + l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //+-+

         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n'//---
         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 0.0f <<" "<< 1.0f << " " <<(float)id << '\n' //--+
         << (leg[0] + l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] + h/2) <<" "
         << 0.0f <<" "<< -1.0f <<" "<< 0.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //+-+

         //BACK
         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n'//---
         << (leg[0] - l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 0.0f <<" "<< 1.0f << " " <<(float)id << '\n' //-+-
         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " <<(float)id << '\n' //++-
         
         << (leg[0] - l/2) <<" "<< (leg[1] - b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 0.0f <<" "<< 0.0f << " " <<(float)id << '\n'//---
         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2) <<" "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 1.0f <<" "<< 0.0f << " " <<(float)id << '\n' //+--
         << (leg[0] + l/2) <<" "<< (leg[1] + b/2) <<" "<< (leg[2] - h/2)<< " "
         << 0.0f <<" "<< 0.0f <<" "<< -1.0f <<" " 
         << 1.0f <<" "<< 1.0f << " " << (float)id; //++-
}
void cylinder(vector<float> center, float height, float radius, ofstream &file, float id){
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
	     << -1.0f << " " << -1.0f << " " <<(float)id <<'\n'
             << center[0] + radius*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + radius*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
             << center[0] + radius*cos(i*res_rad) <<" "<< center[1] + height <<" "<< center[2] + radius*sin(i*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'

             << center[0] + radius*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + radius*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
             << center[0] + radius*cos(i*res_rad) <<" "<< center[1] + height <<" "<< center[2] +radius*sin(i*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
             << center[0] + radius*cos((i+1)*res_rad) <<" "<< center[1] + height <<" "<< center[2] + radius*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n';
    }
}
void circle(vector<float> center,float r1, float r2, ofstream &file, float id){
    float res = 5; // set resolution
    float res_rad = (3.14/180)*res;

    for(int i = 0; i < 360/res; i++){
        file << center[0] + r1*cos(i*res_rad) <<" "<< center[1] <<" "<< center[2] + r1*sin(i*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f << " "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
             << center[0] + r1*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + r1*sin((i+1)*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
             << center[0] + r2*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + r2*sin((i+1)*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'

             << center[0] + r2*cos(i*res_rad) <<" "<< center[1] <<" "<< center[2] + r2*sin(i*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
             << center[0] + r2*cos((i+1)*res_rad) <<" "<< center[1] <<" "<< center[2] + r2*sin((i+1)*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
             << center[0] + r1*cos(i*res_rad) <<" "<< center[1] <<" "<< center[2] + r1*sin(i*res_rad) <<" "
             << 0.0f <<" "<< 1.0f <<" "<< 0.0f <<" "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n';
    }
}

void hemisphere( vector<float> center, float r, ofstream &file, float id){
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
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
                 << center[0] + r*cos((i+1)*res_rad) <<" "<< j         <<" "<< center[2] + r*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
                 << center[0] + r_*cos((i)*res_rad)  <<" "<< j - v_res <<" "<< center[2] + r_*sin((i)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'

                 << center[0] + r_*cos((i)*res_rad)  <<" "<< j - v_res <<" "<< center[2] + r_*sin((i)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
                 << center[0] + r_*cos((i+1)*res_rad)<<" "<< j - v_res <<" "<< center[2] + r_*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
                 << center[0] + r*cos((i+1)*res_rad) <<" "<< j         <<" "<< center[2] + r*sin((i+1)*res_rad) <<" "
	     << n1 << " " << n2 << " "<< n3 << " "
	     << -1.0f << " " << -1.0f << " " <<(float)id << '\n';
        }
        r = r_;
    }
}

void rev_hemisphere( vector<float> center, float r, ofstream &file, float id){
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
            file << center[0] + r*cos(i*res_rad)     <<" "<< -j         <<" "<< center[2] + r*sin(i*res_rad) <<" "
         << n1 << " " << n2 << " "<< n3 << " "
         << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
                 << center[0] + r*cos((i+1)*res_rad) <<" "<< -j         <<" "<< center[2] + r*sin((i+1)*res_rad) <<" "
         << n1 << " " << n2 << " "<< n3 << " "
         << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
                 << center[0] + r_*cos((i)*res_rad)  <<" "<< -j + v_res <<" "<< center[2] + r_*sin((i)*res_rad) <<" "
         << n1 << " " << n2 << " "<< n3 << " "
         << -1.0f << " " << -1.0f << " " <<(float)id << '\n'

                 << center[0] + r_*cos((i)*res_rad)  <<" "<< -j + v_res <<" "<< center[2] + r_*sin((i)*res_rad) <<" "
         << n1 << " " << n2 << " "<< n3 << " "
         << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
                 << center[0] + r_*cos((i+1)*res_rad)<<" "<< -j + v_res <<" "<< center[2] + r_*sin((i+1)*res_rad) <<" "
         << n1 << " " << n2 << " "<< n3 << " "
         << -1.0f << " " << -1.0f << " " <<(float)id << '\n'
                 << center[0] + r*cos((i+1)*res_rad) <<" "<< -j         <<" "<< center[2] + r*sin((i+1)*res_rad) <<" "
         << n1 << " " << n2 << " "<< n3 << " "
         << -1.0f << " " << -1.0f << " " <<(float)id << '\n';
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
    flr.push_back(-76.5);
    flr.push_back(0);
    cuboid(flr, 100, 1, 100, file, 0);
    file <<'\n';
    
    //id = 36

    vector<float> top;
    top.push_back(0);
    top.push_back(-0.5);
    top.push_back(0);
    cuboid(top, 75, 1, 75, file, 1);
    file <<'\n';

    vector<float> leg1;
    leg1.push_back(36.5);
    leg1.push_back(-38.5);
    leg1.push_back(36.5);
    cuboid(leg1, 1, 75, 1, file, 1);
    file <<'\n';

    vector<float> leg2;
    leg2.push_back(-36.5);
    leg2.push_back(-38.5);
    leg2.push_back(36.5);
    cuboid(leg2, 1, 75, 1, file, 1);
    file <<'\n';

    vector<float> leg3;
    leg3.push_back(36.5);
    leg3.push_back(-38.5);
    leg3.push_back(-36.5);
    cuboid(leg3, 1, 75, 1, file, 1);
    file <<'\n';

    vector<float> leg4;
    leg4.push_back(-36.5);
    leg4.push_back(-38.5);
    leg4.push_back(-36.5);
    cuboid(leg4, 1, 75, 1, file, 1);
    file <<'\n';

    //id = 216

    //REFLECTION OBJECTS

    vector<float> plateref;
    plateref.push_back(0);
    plateref.push_back(0);
    plateref.push_back(0);
    cylinder(plateref, -1, 10, file, 2);

    vector<float> plateref_;
    plateref_.push_back(0);
    plateref_.push_back(-1.1);
    plateref_.push_back(0);
    circle(plateref_, 0, 10, file, 2); 

    //id = 1080

    vector<float> liq_ref1;
    liq_ref1.push_back(-9.19);
    liq_ref1.push_back(0);
    liq_ref1.push_back(-9.19);
    cylinder(liq_ref1, -5, 2, file, 3);
    
    vector<float> liq_ref1_;
    liq_ref1_.push_back(-9.19);
    liq_ref1_.push_back(-5);
    liq_ref1_.push_back(-9.19);
    circle(liq_ref1_, 0, 2, file, 3);

    //id = 1944

    vector<float> liq_ref2;
    liq_ref2.push_back(9.19);
    liq_ref2.push_back(0);
    liq_ref2.push_back(-9.19);
    cylinder(liq_ref2, -5, 2, file, 4);
    
    vector<float> liq_ref2_;
    liq_ref2_.push_back(9.19);
    liq_ref2_.push_back(-5);
    liq_ref2_.push_back(-9.19);
    circle(liq_ref2_, 0, 2, file, 4);

    //id = 2808

    vector<float> liq_ref3;
    liq_ref3.push_back(-9.19);
    liq_ref3.push_back(0);
    liq_ref3.push_back(9.19);
    cylinder(liq_ref3, -5, 2, file, 5);
    
    vector<float> liq_ref3_;
    liq_ref3_.push_back(-9.19);
    liq_ref3_.push_back(-5);
    liq_ref3_.push_back(9.19);
    circle(liq_ref3_, 0, 2, file, 5);

    //id = 3672

    vector<float> liq_ref4;
    liq_ref4.push_back(9.19);
    liq_ref4.push_back(0);
    liq_ref4.push_back(9.19);
    cylinder(liq_ref4, -5, 2, file, 6);

    vector<float> liq_ref4_;
    liq_ref4_.push_back(9.19);
    liq_ref4_.push_back(-5);
    liq_ref4_.push_back(9.19);
    circle(liq_ref4_, 0, 2, file, 6);

    //id = 4536

    vector<float> glass_ref1;
    glass_ref1.push_back(9.19);
    glass_ref1.push_back(0);
    glass_ref1.push_back(9.19);
    cylinder(glass_ref1, -10, 3, file, 7);
    cylinder(glass_ref1, -10, 2, file, 7);

    vector<float> glass_ref1_;
    glass_ref1_.push_back(9.19);
    glass_ref1_.push_back(-10);
    glass_ref1_.push_back(9.19);
    circle(glass_ref1_, 2, 3, file, 7);

    //id = 5832

    vector<float> glass_ref2;
    glass_ref2.push_back(-9.19);
    glass_ref2.push_back(0);
    glass_ref2.push_back(9.19);
    cylinder(glass_ref2, -10, 3, file, 8);
    cylinder(glass_ref2, -10, 2, file, 8);

    vector<float> glass_ref2_;
    glass_ref2_.push_back(-9.19);
    glass_ref2_.push_back(-10);
    glass_ref2_.push_back(9.19);
    circle(glass_ref2_, 2, 3, file, 8);

    //id = 7128

    vector<float> glass_ref3;
    glass_ref3.push_back(9.19);
    glass_ref3.push_back(0);
    glass_ref3.push_back(-9.19);
    cylinder(glass_ref3, -10, 3, file, 9);
    cylinder(glass_ref3, -10, 2, file, 9);

    vector<float> glass_ref3_;

    glass_ref3_.push_back(9.19);
    glass_ref3_.push_back(-10);
    glass_ref3_.push_back(-9.19);
    circle(glass_ref3_, 2, 3, file, 9);

    //id = 8424

    vector<float> glass_ref4;
    glass_ref4.push_back(-9.19);
    glass_ref4.push_back(0);
    glass_ref4.push_back(-9.19);
    cylinder(glass_ref4, -10, 3, file, 10);
    cylinder(glass_ref4, -10, 2, file, 10);

    vector<float> glass_ref4_;
    glass_ref4_.push_back(-9.19);
    glass_ref4_.push_back(-10);
    glass_ref4_.push_back(-9.19);
    circle(glass_ref4_, 2, 3, file, 10);

    //id = 9720

    vector<float> rev_bowl_;
    rev_bowl_.push_back(0);
    rev_bowl_.push_back(6);
    rev_bowl_.push_back(0);
    rev_hemisphere(rev_bowl_, 5, file, 21);
    rev_hemisphere(rev_bowl_, 4, file, 21);
    circle(rev_bowl_, 4, 5, file, 21);

    // id = 41904

    vector<float> plate;
    plate.push_back(0);
    plate.push_back(0);
    plate.push_back(0);
    cylinder(plate, 1, 10, file, 2);

    vector<float> plate_;
    plate_.push_back(0);
    plate_.push_back(1);
    plate_.push_back(0);
    circle(plate_, 0, 10, file, 2); 

    //id = 42768

    vector<float> liq1;
    liq1.push_back(-9.19);
    liq1.push_back(0);
    liq1.push_back(-9.19);
    cylinder(liq1, 5, 2, file, 3);
    
    vector<float> liq1_;
    liq1_.push_back(-9.19);
    liq1_.push_back(5);
    liq1_.push_back(-9.19);
    circle(liq1_, 0, 2, file, 3);

    //id = 43632

    vector<float> liq2;
    liq2.push_back(9.19);
    liq2.push_back(0);
    liq2.push_back(-9.19);
    cylinder(liq2, 5, 2, file, 4);
    
    vector<float> liq2_;
    liq2_.push_back(9.19);
    liq2_.push_back(5);
    liq2_.push_back(-9.19);
    circle(liq2_, 0, 2, file, 4);

    //id = 44496

    vector<float> liq3;
    liq3.push_back(-9.19);
    liq3.push_back(0);
    liq3.push_back(9.19);
    cylinder(liq3, 5, 2, file, 5);
    
    vector<float> liq3_;
    liq3_.push_back(-9.19);
    liq3_.push_back(5);
    liq3_.push_back(9.19);
    circle(liq3_, 0, 2, file, 5);

    //id = 45360

    vector<float> liq4;
    liq4.push_back(9.19);
    liq4.push_back(0);
    liq4.push_back(9.19);
    cylinder(liq4, 5, 2, file, 6);
    
    vector<float> liq4_;
    liq4_.push_back(9.19);
    liq4_.push_back(5);
    liq4_.push_back(9.19);
    circle(liq4_, 0, 2, file, 6);
    
    //id = 46224

    vector<float> glass1;
    glass1.push_back(9.19);
    glass1.push_back(0);
    glass1.push_back(9.19);
    cylinder(glass1, 10, 3, file, 7);
    cylinder(glass1, 10, 2, file, 7);

    vector<float> glass1_;
    glass1_.push_back(9.19);
    glass1_.push_back(10);
    glass1_.push_back(9.19);
    circle(glass1_, 2, 3, file, 7);

    //id = 47520

    vector<float> glass2;
    glass2.push_back(-9.19);
    glass2.push_back(0);
    glass2.push_back(9.19);
    cylinder(glass2, 10, 3, file, 8);
    cylinder(glass2, 10, 2, file, 8);

    vector<float> glass2_;
    glass2_.push_back(-9.19);
    glass2_.push_back(10);
    glass2_.push_back(9.19);
    circle(glass2_, 2, 3, file, 8);

    //id = 48816

    vector<float> glass3;
    glass3.push_back(9.19);
    glass3.push_back(0);
    glass3.push_back(-9.19);
    cylinder(glass3, 10, 3, file, 9);
    cylinder(glass3, 10, 2, file, 9);

    vector<float> glass3_;
    glass3_.push_back(9.19);
    glass3_.push_back(10);
    glass3_.push_back(-9.19);
    circle(glass3_, 2, 3, file, 9);

    //id = 50112

    vector<float> glass4;
    glass4.push_back(-9.19);
    glass4.push_back(0);
    glass4.push_back(-9.19);
    cylinder(glass4, 10, 3, file, 10);
    cylinder(glass4, 10, 2, file, 10);

    vector<float> glass4_;
    glass4_.push_back(-9.19);
    glass4_.push_back(10);
    glass4_.push_back(-9.19);
    circle(glass4_, 2, 3, file, 10);

    //id = 51408

    vector<float> bowl_;
    bowl_.push_back(0);
    bowl_.push_back(6);
    bowl_.push_back(0);
    hemisphere(bowl_, 5, file, 11);
    hemisphere(bowl_, 4, file, 11);
    circle(bowl_, 4, 5, file, 11);

    file.close();
};
