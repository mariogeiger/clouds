CXX = g++-4.7
CC = g++-4.7	

CXXFLAGS= `wx-config --cxxflags` -std=c++11 -I math -I opengl -I images -I util
LDLIBS   = `wx-config --libs gl,core,base` -lGLU -lGLEW

VPATH=opengl math images util

all: app

clean:
	rm -f *.o

# à remplacer par le nouveau test vecteur
test_vec2: test_vec2.o 

app: app.o glview.o cloud.o shader.o matrix4.o skybox.o texture.o rsc.o sky30.o

test_array3d: test_array3d.o
