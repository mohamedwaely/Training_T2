
QT = core
QT += network
QT += concurrent

CONFIG += c++17 cmdline

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
    consolereader.cpp \
    main.cpp \
    networkdevice.cpp \
    networkmonitor.cpp \
    pingworker.cpp \
    unixsignalnotifier.cpp \
    writenetworklogs.cpp


HEADERS += \
    consolereader.h \
    networkdevice.h \
    Exceptions/FileException.h \
    Exceptions/FileNotFoundException.h \
    Exceptions/FileOpenException.h \
    Exceptions/FileEmptyException.h \
    Exceptions/FileNotValidException.h \
    networkmonitor.h \
    pingworker.h \
    unixsignalnotifier.h \
    writenetworklogs.h \
    Exceptions/FileWriteException.h


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
