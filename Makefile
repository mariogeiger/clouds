CXX = g++-4.7
CC = g++-4.7


CXXFLAGS = `wx-config --cxxflags` -std=c++11 -I math -I opengl -I images -I util -I physics
LDLIBS   = `wx-config --libs gl,core,base` -lGLU -lGLEW

VPATH=opengl math images util physics

all: test_vecteur2D test_vec2 test_array3d test_mount test_potential test_laplacian

clean:
	rm -f *.o

test_vecteur2D: test_vecteur2D.o vecteur2D.o

test_vec2: test_vec2.o vec2.o

test_vec3: test_vec3.o

test_array3d: test_array3d.o

test_mount: test_mount.o mount.o

test_potential: test_potential.o potential.o mount.o vec2.o

test_laplacian: test_laplacian.o potential.o mount.o vec2.o

test_sky: test_sky.o sky.o

test_gl: test_gl.o glview.o cloud.o shader.o matrix4.o skybox.o texture.o rsc.o sky30.o

potential.dat: test_potential
	./test_potential > potential.dat

graph_potential.pdf: graph_potential.gnu potential.dat
	gnuplot graph_potential.gnu
