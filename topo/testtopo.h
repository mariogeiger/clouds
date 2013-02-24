#ifndef TESTTOPO_H
#define TESTTOPO_H

#include <QGLWidget>
#include "gltopography.h"
#include "mountain.h"

class TestTopo : public QGLWidget
{
    Q_OBJECT
public:
    explicit TestTopo(QWidget *parent = 0);
    
private:
    void initializeGL();
    void resizeGL(int w, int h);
    void paintGL();

    Mountain _m;
    GLTopography _t;
    GLuint _textureId;
};

#endif // TESTTOPO_H
