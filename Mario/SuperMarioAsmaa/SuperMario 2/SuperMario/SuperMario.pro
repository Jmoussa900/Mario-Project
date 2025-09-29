QT       += core gui
QT += multimedia multimediawidgets widgets


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    bullet.cpp \
    cloud.cpp \
    coin.cpp \
    fallitem.cpp \
    game.cpp \
    main.cpp \
    mario.cpp \
    monster.cpp \
    recobstacles.cpp \
    rules.cpp \
    startpage.cpp \
    staticobstacle.cpp \
    store.cpp

HEADERS += \
    bullet.h \
    cloud.h \
    coin.h \
    fallitem.h \
    game.h \
    mario.h \
    monster.h \
    recobstacles.h \
    rules.h \
    startpage.h \
    staticobstacle.h \
    store.h

FORMS += \
    rules.ui \
    startpage.ui \
    store.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    images.qrc \
    sounds.qrc
