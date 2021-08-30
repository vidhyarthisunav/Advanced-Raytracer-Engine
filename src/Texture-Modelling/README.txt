--- THIS PROGRAM CONTAINS SUNAV KUMAR VIDHYARTHI'S SUBMISSION FOR 2002COL781 COMPUTER GRAPHICS CORSE'S ASSIGNMENT2 ---

Please find implemented all the assignment objectives.

To run the assignment please migrate to current directory and run make command.

COMMAND: make

make command runs makefile in the current directory.
Makefile runs following two commands.

1. clang++ gen.cpp -o gen && ./gen
2. clang++ gapp.cpp geom.cpp render.cpp shader.cpp ui.cpp uiGLFW.cpp camera.cpp gwindowGLFW.cpp scenebase.cpp \
	-I/opt/homebrew/include -L/opt/homebrew/lib -lglew -lglfw -framework OpenGL -o main && ./main

Makefile compiles the mesh generator "gen.cpp".
Gen.cpp outputs mesh in text format as "mesh.txt".

Makefile runs gapp and engage the OpenGL engine to render the "mesh.txt".
Output returns on GLFW screen.
GLFW screen is interactive.

For any problem faced, 
please contact (+91) 99908 92876
OR
email at vidhyarthisunav@gmail.com.

THANK YOU!

Have a nice day :)



