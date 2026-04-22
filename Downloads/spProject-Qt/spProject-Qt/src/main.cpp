#include <QApplication>
#include "gui/MainWindow.h"
#include "../src/dataStore/dataStore.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("Virtual Hackathon Manager");
    app.setOrganizationName("spProject");

    // Load data from files on startup
    loadData();

    MainWindow window;
    window.show();

    int ret = app.exec();

    // Save data when app closes
    saveData();
    return ret;
}
