#include <QCoreApplication>
#include <QStringList>
#include <QByteArray>
#include <QImage>
#include <QFile>
#include <iostream>

using namespace std;

void showHelp();
QByteArray convertImageToRaw(const QImage &img);
void writeData(const QByteArray &data, const QString &fileName);

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QStringList args = a.arguments();

    if (args.size() != 3)
        showHelp();
    
    if (args[1] == "-image") {
        QByteArray data = convertImageToRaw(QImage(args[2]));
        writeData(data, args[2]);
        return 0;
    }

    if (args[1] == "-raw") {
        QFile f(args[2]);
        if (!f.open(QIODevice::ReadOnly)) {
            cerr << "error while opening the file" << endl;
            return 1;
        }
        QByteArray data = f.readAll();
        writeData(data, args[2]);
        return 0;
    }

    showHelp();
    return 1;
}

void showHelp()
{
    cerr << "to convert an image (jpeg, png, ...) to raw and write it in a C header file type" << endl;
    cerr << "   resource -image example.jpeg > example.h" << endl;
    cerr << endl;
    cerr << "to directly write a file to a C header file type" << endl;
    cerr << "   resource -raw example.txt > example.h" << endl;
}

QByteArray convertImageToRaw(const QImage &img)
{
    QImage converted = img.convertToFormat(QImage::Format_RGB888);
    QByteArray data((const char *)converted.bits(), converted.byteCount());
    return data;
}

void writeData(const QByteArray &data, const QString &fileName)
{
    QString name = fileName;
    name.replace(QRegExp("\\W"), "_");
    string define = name.toUpper().toStdString();
    string variableName = name.toStdString();
//    cout << "#ifndef __" << define << "__" << endl;
//    cout << "#define __" << define << "__" << endl;

    cerr << "const unsigned int " << variableName << "_size;" << endl;
    cout << "const unsigned int " << variableName << "_size = " << data.size() << ";" << endl;

    cerr << "const unsigned char " << variableName << "[];" << endl;
    cout << "const unsigned char " << variableName << "[] = {" << endl;
    for (int i = 0; i < data.size(); ++i) {
        QString n = QString::number((unsigned char)data[i], 16);
        if (n.size() == 1)
            n.prepend('0');
        cout << "0x" << n.toAscii().constData() << ",";
        if (i % 12 == 11)
            cout << endl;
    }
    cout << "};" << endl;
//    cout << "#endif" << endl;
}
