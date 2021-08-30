This is 2002COL781 - COMPUTER GRAPHICS ASSIGNMENT 1 SUBMISSION OF SUNAV KUMAR VIDHYARTHI, 2017ME10618.

For any problem related to compilation of the code, please contact:
SUNAV KUMAR VIDHYARTHI
Ph. (+91) 9990892876
Email. vidhyarthisunav@gmail.com, me1170618@iitd.ac.in

Set 2002COL781_A1 as your current directory and compile main.cpp using the following command:
Build the executable -
  clang++ main.cpp -o main \
    -Xpreprocessor -fopenmp \
    -I/opt/homebrew/opt/libomp/include \
    -L/opt/homebrew/opt/libomp/lib \
    -lomp \
    -I/opt/homebrew/include \
    -L/opt/homebrew/lib \
    -lglfw -lglew -framework OpenGL
Run main.cpp -
  ./main

main.cpp THROWING ERROR? => compile and run out-ppm.cpp using following commands
g++ out-ppm.cpp -o out-ppm
./out-ppm
This will replace out.ppm and you can adjust parameters from out-ppm.cpp/main() to get different output

I used to run main.cpp using the following command:
clang++ main.cpp -o main \
  -Xpreprocessor -fopenmp \
  -I/opt/homebrew/opt/libomp/include \
  -L/opt/homebrew/opt/libomp/lib \
  -lomp \
  -I/opt/homebrew/include \
  -L/opt/homebrew/lib \
  -lglfw -lglew -framework OpenGL && ./main

Program takes around a minute to generate the image consisting of
almost everything as in the assignment.

Program is not optimized for time and memory. This code is a sequential program, no parallelization.

Sample images are included in the Samples folder in the current directory.

Please make sure the following header files are included in main.cppp
Header:{
    #include <stdio.h>
    #include <stdlib.h>
    #include <iostream>
    #include <limits>
    #include <cmath>
    #include <fstream>
    #include <vector>
    #include "geometry.h"
    #include "GL/glew.h"
    #include <GLFW/glfw3.h>
}
Dependencies:{
    geometry.h
    glfw,
    GLEW,
    GL
}

Please make sure geometry.h is in the current directory with main.cpp.
THANK YOU!
