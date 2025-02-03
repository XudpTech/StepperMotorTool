QT       += core gui
QT       += charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/common/CommonUtil.cpp \
    src/main.cpp \
    src/steppermotor/SMotionEx.c \
    src/steppermotor/StepperMotorMath.c \
    src/steppermotor/TrapezoidMotion.c \
    src/view/mainwindow.cpp


HEADERS += \
    src/common/CommonType.h \
    src/common/CommonUtil.h \
    src/steppermotor/SMotionEx.h \
    src/steppermotor/StepperMotorMath.h \
    src/steppermotor/TrapezoidMotion.h \
    src/view/mainwindow.h

INCLUDEPATH += \
    src/ \
    src/view \
    src/common \
    src/steppermotor

FORMS += \
    res/layout/mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
