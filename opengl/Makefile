CXX=g++-4.7
CXXFLAGS = `wx-config --cxxflags` -std=c++0x
LDLIBS   = `wx-config --libs gl,core,base` -lGLU -lGLEW
 
TARGETS=exemple_wxw_01  exemple_wxw_02  exemple_wxw_03  \
exemple_wxw_04  exemple_wxw_05 exemple_wxw_06 test shadertest
 
all:: $(TARGETS)
 
new: mrproper all
 
mrproper: clean
	@-/bin/rm -fr $(TARGETS)
 
clean:
	@-/bin/rm -f *.o

shadertest: shader.o shadertest.o cloud.o
	$(CXX) -g $(CXXFLAGS) $^ $(LDLIBS) -o $@

.cc.o:
	$(CXX) -g $(CXXFLAGS) -c $*.cc

matrix4.o: ../math/matrix4.cc
	$(CXX) -g $(CXXFLAGS) -c ../math/matrix4.cc -o $@
