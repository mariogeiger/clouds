CXX = g++

CXXFLAGS= `wx-config --cxxflags` -std=c++11 -g -I math -I opengl
LDLIBS   = `wx-config --libs gl,core,base` -lGLU -lGLEW

VPATH=opengl math

#.cc.o:
#	$(CXX) $(CXXFLAGS) -c $*.cc

shadertest: shader.o shadertest.o cloud.o matrix4.o
	$(CXX) $(CXXFLAGS) $^ $(LDLIBS) -o $@

clean:
	rm -f *.o
