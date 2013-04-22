CXX = g++
CC = g++

CXXFLAGS = -g `wx-config --cxxflags` -std=c++11 -I math -I opengl -I images -I util -I physics -I view -I control
LDLIBS   = `wx-config --libs gl,core,base` -lGLU -lGLEW

VPATH=opengl math images util physics view control

TESTS  = test_vecteur2D test_vec2 test_array3d test_mount test_potential test_wind test_sky test_gl test_xml test_system test_mountrange test_parser test_progressbar
GRAPHS = graph_potential.pdf graph_sky.pdf graph_mountrange.pdf

all: $(TESTS)
graphs: $(GRAPHS)

clean:
	rm -f *.o $(TESTS) $(GRAPHS)

test_vecteur2D: test_vecteur2D.o vecteur2D.o

test_vec2: test_vec2.o vec2.o

test_vec3: test_vec3.o

test_array3d: test_array3d.o

test_mount: test_mount.o mountsimple.o mount.o

test_potential: test_potential.o potential.o mountsimple.o mount.o vec2.o progressbar.o

test_wind: test_wind.o potential.o mountsimple.o mount.o vec2.o progressbar.o 

test_sky: test_sky.o sky.o potential.o vec2.o mountsimple.o mount.o progressbar.o

test_gl: test_gl.o glview.o cloud.o shader.o matrix4.o skybox.o texture.o rsc.o sky30.o mountsimple.o mountrange.o mountraw.o mount.o

test_xml: test_xml.o xml.o

test_system: test_system.o system.o potential.o sky.o vec2.o mountsimple.o progressbar.o

test_mountrange: test_mountrange.o mountsimple.o mountrange.o mountraw.o mount.o

test_progressbar: test_progressbar.o progressbar.o

test_parser: test_parser.o parser.o xml.o mountrange.o mountsimple.o mountraw.o system.o vec2.o sky.o potential.o progressbar.o

potential.dat: test_potential
	./test_potential -mount > potential.dat

graph_potential.pdf: graph_potential.gnu potential.dat
	gnuplot graph_potential.gnu

solve.dat: test_laplacian
	./test_laplacian -mount > solve.dat
	
graph_wind.pdf:
	gnuplot graph_solve.gnu

sky.dat: test_sky
	./test_sky > sky.dat

graph_sky.pdf: graph_sky.gnu sky.dat
	gnuplot graph_sky.gnu

mountrange.dat: test_mountrange
	./test_mountrange > mountrange.dat
	
graph_mountrange.pdf: graph_mountrange.gnu mountrange.dat
	gnuplot graph_mountrange.gnu

wind.dat: test_wind
	./test_wind -mount > wind.dat
	
graph_wind.pdf: graph_wind.gnu wind.dat
	gnuplot graph_wind.gnu
