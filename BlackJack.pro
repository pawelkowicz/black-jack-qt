QT       += core gui multimedia
QMAKE_LFLAGS += -Wl,--stack,16777216


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Bet.cpp \
    Button.cpp \
    Card.cpp \
    CroupierAmount.cpp \
    Game.cpp \
    Info.cpp \
    Money.cpp \
    PlayerAmount.cpp \
    Quit.cpp \
    Token.cpp \
    Volume.cpp \
    main.cpp

HEADERS += \
    Bet.h \
    Button.h \
    Card.h \
    CroupierAmount.h \
    Game.h \
    Info.h \
    Money.h \
    PlayerAmount.h \
    Quit.h \
    Token.h \
    Volume.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc \
    res2.qrc

RC_ICONS = icon.ico
