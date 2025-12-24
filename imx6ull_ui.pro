QT       += core gui
QT       += network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


# arm板卡构建时打开
#LIBS += $$PWD/qt_external_libs/arm/libcomponents.a
#INCLUDEPATH += $$PWD/qt_external_libs/arm/include

# X86主机构建时打开
LIBS += $$PWD/qt_external_libs/x86/libcomponents.a
INCLUDEPATH += $$PWD/qt_external_libs/x86/include


SOURCES += \
    SocketManager.cpp \
    main.cpp \
    widget.cpp

HEADERS += \
    SocketManager.h \
    widget.h

FORMS += \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
