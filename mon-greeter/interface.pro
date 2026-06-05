QT       += core gui widgets
TARGET    = interface
TEMPLATE  = app
SOURCES  += main.cpp mainwindow.cpp
HEADERS  += mainwindow.h
FORMS    += mainwindow.ui
CONFIG   += c++11

# LightDM — chemin corrigé
LIBS        += -llightdm-qt5-3
INCLUDEPATH += /usr/include/lightdm-qt5-3
