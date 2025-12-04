#include <QApplication>
#include "xneopad_window.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QApplication::setStyle("Fusion");

    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(30, 30, 30));
    darkPalette.setColor(QPalette::WindowText, QColor(212, 212, 212));
    darkPalette.setColor(QPalette::Base, QColor(37, 37, 38));
    darkPalette.setColor(QPalette::Text, QColor(212, 212, 212));
    darkPalette.setColor(QPalette::Button, QColor(45, 45, 48));
    darkPalette.setColor(QPalette::ButtonText, QColor(212, 212, 212));
    app.setPalette(darkPalette);

    XNeoPad_Window w;
    w.resize(1100, 750);
    w.show();
    return app.exec();
}
