all:
	clang++ gen.cpp -o gen && ./gen && \
	clang++ gapp.cpp geom.cpp render.cpp shader.cpp ui.cpp uiGLFW.cpp camera.cpp gwindowGLFW.cpp scenebase.cpp \
	-I/opt/homebrew/include -L/opt/homebrew/lib \
	-lglfw -lglew -framework OpenGL -o main && ./main