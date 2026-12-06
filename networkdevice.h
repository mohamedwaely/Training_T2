#ifndef NETWORKDEVICE_H
#define NETWORKDEVICE_H

#include <QObject>

class NetworkDevice : public QObject
{
    Q_OBJECT
public:
    explicit NetworkDevice(QString device_name, QString IP, QObject *parent = nullptr);
    virtual ~NetworkDevice();

    void doStatusChange(bool status);

    QString deviceName(){
        return this->device_name;
    }

    QString IP_Address(){
        return this->IP;
    }

    bool Is_Online(){
        return this->isOnline;
    }


signals:
    void statusChanged(QString deviceName, bool isOnline);

private:
    QString device_name, IP;
    bool isOnline=false;
};

#endif // NETWORKDEVICE_H
