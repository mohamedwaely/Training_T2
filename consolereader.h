#ifndef CONSOLEREADER_H
#define CONSOLEREADER_H

#include <QObject>
#include <QSocketNotifier>

#include "unixsignalnotifier.h"

class ConsoleReader : public QObject
{
    Q_OBJECT
public:
    explicit ConsoleReader(QObject *parent = nullptr);

signals:
    void pause();
    void resume();
    void status();
    void quit();

public slots:
    void consoleMessage();

private:
    QSocketNotifier notifier;
    UnixSignalNotifier signalNotifier;
};

#endif // CONSOLEREADER_H
