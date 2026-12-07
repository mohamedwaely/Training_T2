#ifndef NETWORKMONITOR_H
#define NETWORKMONITOR_H

#include <QObject>
#include <QDebug>
#include <QProcess>

#include "networkdevice.h"

class NetworkMonitor : public QObject
{
    Q_OBJECT
public:
    explicit NetworkMonitor(QObject *parent = nullptr);
    virtual ~NetworkMonitor();

    void Write_Network_Logs(QString &device_name, QString &status, const QString &fileName);

signals:

public slots:
    void onDeviceStatusChanged(QString device_name, bool isOnline);

    void IP_Activity_Checker();

    void set_M_devices(QList<NetworkDevice*> devices){
        this->m_devices=devices;
        for (NetworkDevice *device : m_devices) {
            connect(device, &NetworkDevice::statusChanged,
                    this, &NetworkMonitor::onDeviceStatusChanged);
        }
    }
private:
    QList<NetworkDevice*>m_devices;
};

#endif // NETWORKMONITOR_H
