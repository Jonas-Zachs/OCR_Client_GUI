#include "OCR_Client_GUI.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    OCR_Client_GUI window;
    window.show();
    return app.exec();
}
