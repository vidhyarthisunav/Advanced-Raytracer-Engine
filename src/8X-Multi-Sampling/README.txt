--- THIS PROGRAM CONTAINS SUNAV KUMAR VIDHYARTHI'S SUBMISSION FOR 2002COL781 COMPUTER GRAPHICS COURSE'S ASSIGNMENT3 ---

Please find implemented all the assignment objectives.

To run the assignment please migrate to current directory and run make command.

COMMAND: make

make command runs makefile in the current directory.
Makefile runs following command.

g++ gen.cpp -o gen && ./gen && g++ gapp.cpp geom.cpp render.cpp shader.cpp ui.cpp uiGLFW.cpp camera.cpp gwindowGLFW.cpp scenebase.cpp -lglfw -lGLEW -lGL -lX11 -lpthread -lXrandr -lXi -ldl -lXxf86vm -o main && ./main b

1. To change the filter type change the command line argument b for box type filter, t for triangle filter and u for computer generated mip maps.

2. These arguments can either be changed by editing the makefile or the above command can be run in the terminal and be edited there also.

3. Press Q to switch between illuminations models.

4. Press W to render the model without any illumination model.

The command compiles the mesh generator "gen.cpp".
Gen.cpp outputs mesh in text format as "mesh.txt".

The command runs gapp and engage the OpenGL engine to render the "mesh.txt".
Output returns on GLFW screen.
GLFW screen is interactive.

For any problem faced, 
please contact (+91) 99908 92876
OR
email at vidhyarthisunav@gmail.com.

THANK YOU!

Have a nice day :)



