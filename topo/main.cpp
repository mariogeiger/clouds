#include <QApplication>
#include "testtopo.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    TestTopo t;
    t.show();
    
    return a.exec();
}
