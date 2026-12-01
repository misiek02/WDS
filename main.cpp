#include "mainwindow.hh"
#include "theme.hh"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Theme::apply(a);

    MainWindow w;
    w.show();
    return a.exec();
}
