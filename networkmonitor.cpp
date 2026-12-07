#include "networkmonitor.h"

#include <QDebug>
#include <QFile>
#include <QDate>
#include <QTime>

#include <writenetworklogs.h>

NetworkMonitor::NetworkMonitor(QObject *parent)
    : QObject{parent}
{
    qInfo()<<this<<" Constructor "<<" NetworkMonitor => "<<parent;

}

NetworkMonitor::~NetworkMonitor(){
    qInfo()<<this<<" Destructor "<<" NetworkMonitor => "<<parent();

    qDeleteAll(m_devices.begin(), m_devices.end());
    m_devices.clear();

}


void NetworkMonitor::onDeviceStatusChanged(QString device_name, bool isOnline){
    QString STATUS = (isOnline == true)? "ONLINE" : "OFFLINE";

    qInfo()<<"The Device that holds name: "<< device_name<<" is CHANGED to: "<< STATUS;
    WriteNetworkLogs::Write_Logs(device_name, STATUS, "network_log.txt");
}


void NetworkMonitor::IP_Activity_Checker(){

    qInfo()<<"--------------- SCAN CYCLE ----------";

    foreach (NetworkDevice *device, this->m_devices) {
         QProcess *pingprocess=new QProcess();
        connect(pingprocess, &QProcess::finished, this, [=](int exitCode, QProcess::ExitStatus exitStatus){
            bool active=0;
            if(exitStatus==QProcess::NormalExit && exitCode==0){
                active=1;
            }
            //connect(device, &NetworkDevice::statusChanged, this, &NetworkMonitor::onDeviceStatusChanged);

            device->doStatusChange(active);

            pingprocess->deleteLater();

        });

        pingprocess->start("ping", QStringList()<<"-c"<<"1"<<device->IP_Address());

    }



}

