#include "networkdevice.h"

#include <QDebug>

NetworkDevice::NetworkDevice(QString deviceName, QString Ip, QObject *parent)
    : QObject{parent}
{
    this->device_name = deviceName;
    this->IP = Ip;

    qInfo()<<this<<" Constructor of "<<this->device_name<<" with IP "<<this->IP<<" Parent_Object => "<<parent;

}


NetworkDevice::~NetworkDevice(){

    qInfo()<<this<<" Destructor of "<<this->device_name<<" with IP "<<this->IP<<" Parent_Object => "<<parent();

}

void NetworkDevice::recordPingResults(QString device_name, QString ip, bool status, double latency_ms){
    if(status){
        ++successCount;
        totalLatency+=latency_ms;
        maxLatency = qMax(maxLatency,latency_ms);
        latency_MS=latency_ms;
        if(consecutiveFailures >= 3){
            consecutiveFailures=0;
            emit deviceRecovory(device_name, ip, latency_ms);
        }
    }
    else{
        ++consecutiveFailures;
        if(consecutiveFailures == 3){
            emit deviceDownAlert(device_name, ip, consecutiveFailures);
        }
    }
}

void NetworkDevice::doStatusChange(bool status){
    if(status!=this->isOnline){
        this->isOnline=status;
        emit NetworkDevice::statusChanged(this->device_name, this->isOnline, this->latency_MS);
    }
}
