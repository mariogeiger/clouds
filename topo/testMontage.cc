#include <QApplication>
#include <iostream>
#include "testtopo.h"
using namespace std;

int main(int argc, char *argv[])
{
    Mountain m;
    m.setCenter(15.0, 15.0);
    m.setHeight(18.0);
    m.setSigma(5.0, 10.0);
    for (int x = 0; x < 30; ++x)
    for (int y = 0; y < 30; ++y)
        cout << x << " " <<  y << " " << m.altitude(x, y) << endl;

    QApplication a(argc, argv);

    TestTopo t;
    t.show();
    
    return a.exec();
}
