CXX = g++
CC = g++

CXXFLAGS= `wx-config --cxxflags` -std=c++11 -g -I math -I opengl
LDLIBS   = `wx-config --libs gl,core,base` -lGLU -lGLEW -g

VPATH=opengl math

clean:
	rm -f *.o


shadertest: shader.o shadertest.o cloud.o matrix4.o

main: main.o glview.o cloud.o shader.o matrix4.o
