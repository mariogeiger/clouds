#-------------------------------------------------
#
# Project created by QtCreator 2013-02-24T22:08:04
#
#-------------------------------------------------

QT       += core gui opengl

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = test3D
TEMPLATE = app


SOURCES += main.cpp\
        widget.cpp \
    ../topo/gltopography.cpp \
    ../topo/mountain.cpp \
    ../topo/topography.cpp \
    ../clouds/glvolumic.cpp

HEADERS  += widget.h \
    ../topo/gltopography.h \
    ../topo/mountain.h \
    ../topo/topography.h \
    ../clouds/glvolumic.h

INCLUDEPATH += ..

