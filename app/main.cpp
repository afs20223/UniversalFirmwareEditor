#include <QApplication>
#include "MainWindow.hpp"

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("UFE");
    QApplication::setApplicationVersion("0.1.0");

    MainWindow w;
    w.show();
    return app.exec();
}