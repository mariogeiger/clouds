#include "testtopo.h"

TestTopo::TestTopo(QWidget *parent) :
    QGLWidget(parent)
{
    _m.setCenter(150.0, 0.0);
    _m.setSigma(30.0,40.0);
    _m.setHeight(50.0);
}

void TestTopo::initializeGL()
{
    _t.initializeGL();
    _t.initializeBuffer(_m, 10.0, 31, 31);

    QImage img(3, 3, QImage::Format_ARGB32);
    img.setPixel(0, 0, 0x00FF0000);
    img.setPixel(1, 0, 0xFF00FF00);
    img.setPixel(2, 0, 0xFF0000FF);
    img.setPixel(0, 1, 0xFFFF0000);
    img.setPixel(1, 1, 0xFF00FF00);
    img.setPixel(2, 1, 0xFF0000FF);
    img.setPixel(0, 2, 0xFFFF0000);
    img.setPixel(1, 2, 0xFF00FF00);
    img.setPixel(2, 2, 0xFFFFFFFF);
//    img.load("test.jpeg");
    _textureId = bindTexture(img);
}

void TestTopo::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
    QMatrix4x4 p;
    p.perspective(50.0, qreal(w)/qreal(h?h:1), 0.1, 1000.0);
    _t.setProjection(p);
}

void TestTopo::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    QMatrix4x4 v;
    v.lookAt(QVector3D(-100.0, 0.0, 100.0), QVector3D(150.0, 0.0, 0.0), QVector3D(0.0, 0.0, 1.0));
    _t.setView(v);
    _t.drawGL(_textureId);
}
