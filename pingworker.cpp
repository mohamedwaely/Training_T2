#include "pingworker.h"

#include<QTimer>
#include <QThread>
#include<QMutex>
#include <QPointer>
#include <QFuture>
#include <QPair>
#include <QtConcurrent>
#include <QFutureWatcher>

PingWorker::PingWorker(QObject *parent)
    : QObject{parent}
{
    qInfo()<<this<<" Constructor, on thread "<<QThread::currentThread();
    processThreadPool.setMaxThreadCount(2);
}

PingWorker::~PingWorker()
{
    qInfo()<<this<<" Destructor, on thread "<<QThread::currentThread();
    processThreadPool.clear();
    processThreadPool.waitForDone();

}

void PingWorker::doPinging(const QList<NetworkDevice *> &m_devices)
{
    qInfo()<<"PING; "<<QThread::currentThread();

    QMutexLocker locker(&devicesMutex); //lock
    qInfo() << "devicesMutex =" << &devicesMutex;

    for (NetworkDevice *device : m_devices) {

        if (!device) continue;

        const QString pingedName = device->deviceName();
        const QString pingedIp   = device->IP_Address();

        ++processCounter;

        QPointer<NetworkDevice> dev(device);

        QFuture<QPair<bool,double>> future = QtConcurrent::run(&processThreadPool, [pingedIp]{
            QProcess process;
            process.start("ping", {"-c", "1", pingedIp});

            const bool isDone = process.waitForFinished(2000);

            if(!isDone){
                process.kill();
                process.waitForFinished();
            }

            bool active=0;
            double latency=0.0;


            if (isDone && process.exitStatus() == QProcess::NormalExit && process.exitStatus()== 0) {
                qInfo()<<"****** "<<pingedIp<<" => "<<QThread::currentThread();
                const QString out = QString::fromLocal8Bit(process.readAllStandardOutput());
                const int pos = out.indexOf("time=");
                if (pos != -1) {
                    const int start = pos + 5;
                    const int end = out.indexOf(' ', start);
                    bool ok = false;
                    const double val = out.mid(start, end - start).toDouble(&ok);
                    if (ok) { active = true; latency = val; }
                }
            }

            QPair<bool,double> res;
            res.first=active;
            res.second=latency;
            return res;

        });

        QFutureWatcher<QPair<bool,double>>* watcher=new QFutureWatcher<QPair<bool,double>>();
        watcher->setFuture(future);

        connect(watcher, &QFutureWatcher<QPair<bool,double>>::finished, this, [this, watcher, dev, pingedName, pingedIp]{
            const QPair<bool,double> result = watcher->result();

            {
                QMutexLocker locker(&devicesMutex);
                if(dev && dev->deviceName() == pingedName && dev->IP_Address()==pingedIp){
                    dev->recordPingResults(pingedName, pingedIp, result.first, result.second);
                    dev->doStatusChange(result.first);
                }
            }

            --processCounter;
            watcher->deleteLater();

        });

    }

}
