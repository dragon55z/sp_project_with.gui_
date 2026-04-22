QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = spProject
TEMPLATE = app

SOURCES += \
    src/main.cpp \
    src/gui/MainWindow.cpp \
    src/gui/LoginDialog.cpp \
    src/gui/DashboardWidget.cpp \
    src/gui/TeamsWidget.cpp \
    src/gui/JudgesWidget.cpp \
    src/gui/EvaluationsWidget.cpp \
    src/gui/RegisterTeamWidget.cpp \
    src/gui/AddEvaluationWidget.cpp \
    src/config/builders.cpp \
    src/dataStore/dataStore.cpp \
    src/database/dbApi.cpp \
    src/database/getShard.cpp \
    src/database/saveShard.cpp \
    src/projectLogic/analytics.cpp \
    src/projectLogic/auth.cpp \
    src/projectLogic/compute.cpp \
    src/projectLogic/crud.cpp \
    src/projectLogic/validations.cpp \
    src/utils/conversionUtils.cpp \
    src/utils/deserializationUtils.cpp \
    src/utils/numericUtils.cpp \
    src/utils/otherUtils.cpp \
    src/utils/serializationUtils.cpp \
    src/utils/stringUtils.cpp

HEADERS += \
    src/gui/MainWindow.h \
    src/gui/LoginDialog.h \
    src/gui/DashboardWidget.h \
    src/gui/TeamsWidget.h \
    src/gui/JudgesWidget.h \
    src/gui/EvaluationsWidget.h \
    src/gui/RegisterTeamWidget.h \
    src/gui/AddEvaluationWidget.h \
    src/config/builders.hpp \
    src/config/config.hpp \
    src/dataStore/dataStore.hpp \
    src/database/dbApi.hpp \
    src/database/getShard.hpp \
    src/database/saveShard.hpp \
    src/projectLogic/analytics.hpp \
    src/projectLogic/auth.hpp \
    src/projectLogic/compute.hpp \
    src/projectLogic/crud.hpp \
    src/projectLogic/validations.hpp \
    src/utils/conversionUtils.hpp \
    src/utils/deserializationUtils.hpp \
    src/utils/numericUtils.hpp \
    src/utils/otherUtils.hpp \
    src/utils/serializationUtils.hpp \
    src/utils/stringUtils.hpp

FORMS += \
    src/gui/MainWindow.ui \
    src/gui/LoginDialog.ui \
    src/gui/RegisterTeamWidget.ui \
    src/gui/AddEvaluationWidget.ui

# Path to data files - update this to your machine's path
DEFINES += DATA_PATH=\\\"$$PWD/dataFiles/\\\"

RESOURCES += resources.qrc
