#ifndef PINGWORKER_H
#define PINGWORKER_H

#include <QObject>
#include <QDebug>
#include <QProcess>
#include <QMutex>
#include <QMutexLocker>
#include <QThreadPool>

#include <networkdevice.h>


class PingWorker : public QObject
{
    Q_OBJECT
public:
    explicit PingWorker(QObject *parent = nullptr);
    virtual ~PingWorker();

    QMutex devicesMutex;

signals:

public slots:
    void doPinging(const QList<NetworkDevice*> &m_devices);

private:
    QThreadPool processThreadPool;
    int processCounter =0;

};

#endif // PINGWORKER_H
