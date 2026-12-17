#ifndef UNIXSIGNALNOTIFIER_H
#define UNIXSIGNALNOTIFIER_H

#include <QObject>
#include<QSocketNotifier>

class UnixSignalNotifier : public QObject
{
    Q_OBJECT
public:
    explicit UnixSignalNotifier(QObject *parent = nullptr);
    virtual ~UnixSignalNotifier();

    // Unix signal handlers.
    static void intSignalHandler(int unused);
    static void termSignalHandler(int unused);

signals:

public slots:
    // Qt signal handlers.
    void handleSigInt();
    void handleSigTerm();
    void consoleInput(const QString &message);

private:
    static int sigIntFd[2];
    static int sigtermFd[2];

    QSocketNotifier *snInt;
    QSocketNotifier *snTerm;
};

#endif // UNIXSIGNALNOTIFIER_H
