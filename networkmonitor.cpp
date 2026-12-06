#include "networkmonitor.h"

#include <QDebug>
#include <QFile>
#include <QDate>
#include <QTime>

#include "Exceptions/FileOpenException.h"
#include "Exceptions/FileNotFoundException.h"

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

void NetworkMonitor::Write_Network_Logs(QString &device_name, QString &status, const QString &file_name){
    QFile file(file_name);
    if(!file.exists()){
        throw FileNotFoundException(file_name);
    }
    if(!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)){
        throw FileOpenException(file_name, file.errorString());
    }


    QTextStream stream(&file);

    QDate day_date = QDate::currentDate();
    QTime time = QTime::currentTime();

    stream<<device_name<<"  "<< status << "  " << day_date.toString("yyyy-MM-dd") <<"  "<< time.toString("HH:mm:ss")<<"\r\n";

}


void NetworkMonitor::onDeviceStatusChanged(QString device_name, bool isOnline){
    QString STATUS = (isOnline == true)? "ONLINE" : "OFFLINE";

    qInfo()<<"The Device that holds name: "<< device_name<<" is CHANGED to: "<< STATUS;
    this->Write_Network_Logs(device_name, STATUS, "network_log.txt");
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
            connect(device, &NetworkDevice::statusChanged, this, &NetworkMonitor::onDeviceStatusChanged);

            device->doStatusChange(active);

            pingprocess->deleteLater();

        });

        pingprocess->start("ping", QStringList()<<"-c"<<"1"<<device->IP_Address());

    }



}

