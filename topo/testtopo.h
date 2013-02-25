#ifndef TESTTOPO_H
#define TESTTOPO_H

#include <QGLWidget>
#include <QTime>
#include "gltopography.h"
#include "mountain.h"
#include "clouds/glvolumic.h"

class TestTopo : public QGLWidget
{
    Q_OBJECT
public:
    explicit TestTopo(QWidget *parent = 0);
    
private:
    void initializeGL();
    void resizeGL(int w, int h);
    void paintGL();

    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void mouseMoveEvent(QMouseEvent *e);

    void timerEvent(QTimerEvent *);

    Mountain _m;
    GLTopography _t;
    GLuint _textureId2D;

    QVector3D up, right, forward;
    QVector3D camera;
    QTime time;
    int keys;
};

#endif // TESTTOPO_H
