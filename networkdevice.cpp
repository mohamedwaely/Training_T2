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

void NetworkDevice::doStatusChange(bool status){
    if(status!=this->isOnline){
        this->isOnline=status;
        emit NetworkDevice::statusChanged(this->device_name, this->isOnline);
    }
}