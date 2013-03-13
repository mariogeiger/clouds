CXX = g++
CC = $(CXX)
CXXFLAGS = -std=c++0x

all: testvec2

testvec2: testvec2.o vec2.o
testvecteur2D: testvecteur2D.o vecteur2D.o

testvecteur2D.o: testvecteur2D.cc vecteur2D.hh
vecteur2D.o: vecteur2D.cc vecteur2D.hh
vec2.o: vec2.cc vec2.hh
testvec2.o: testvec2.cc vec2.hh
