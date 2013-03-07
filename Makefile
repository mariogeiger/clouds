CXX = g++-4.7
CC = g++-4.7	

CXXFLAGS= `wx-config --cxxflags` -std=c++11 -I math -I opengl -I images
LDLIBS   = `wx-config --libs gl,core,base` -lGLU -lGLEW

VPATH=opengl math images

all: app

clean:
	rm -f *.o

shadertest: shader.o shadertest.o cloud.o matrix4.o

app: app.o glview.o cloud.o shader.o matrix4.o skybox.o texture.o rsc.o sky30.o
