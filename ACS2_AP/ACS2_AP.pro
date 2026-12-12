QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Appl/ApplUtils/Timer/Timer.cpp \
    Appl/Application/Application.cpp \
    Appl/Application/Console.cpp \
    Appl/HMI/HMIManager/HMIManager.cpp \
    Appl/HMI/WindowHome/WindowHome.cpp \
    Appl/HMI/WindowMain/WindowMain.cpp \
    Appl/Parameters/ParametersAudio/ParametersAudio.cpp \
    Appl/Parameters/ParametersManager/ParametersManager.cpp \
    main.cpp

HEADERS += \
    Appl/ApplUtils/Timer/Timer.h \
    Appl/Application/Application.h \
    Appl/Application/Console.h \
    Appl/HMI/HMIManager/HMIManager.h \
    Appl/HMI/WindowHome/WindowHome.h \
    Appl/HMI/WindowMain/WindowMain.h \
    Appl/Parameters/ParametersAudio/ParametersAudio.h \
    Appl/Parameters/ParametersManager/ParametersManager.h

FORMS += \


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
