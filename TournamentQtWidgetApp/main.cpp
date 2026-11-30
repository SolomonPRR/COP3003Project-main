#include "TournamentQtWidgetApp.h"
#include <QtWidgets/QApplication>
#include "TournamentBridge.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include <QMessageBox>
#include <QDebug>

int main(int argc, char* argv[])
{

    QApplication app(argc, argv);
    if (!TeamStore::load()) {
        QMessageBox::critical(nullptr, "Load Failed",
            "Could not read teams.txt. Team records were not loaded.");
        return 1;
    }
    QObject::connect(&app, &QCoreApplication::aboutToQuit, []() {
        if (!TeamStore::save()) {
            qCritical() << "Could not save teams.txt when the application closed.";
        }
    });
    TournamentQtWidgetApp window;
    window.show();
    return app.exec();

}