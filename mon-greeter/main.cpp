#include <QApplication>
#include <QScreen>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Récupérer la taille exacte de l'écran
    QRect screen = app.primaryScreen()->geometry();

    MainWindow w;
    w.setGeometry(screen);    
    w.showFullScreen();       // Plein écran

    return app.exec();
}
