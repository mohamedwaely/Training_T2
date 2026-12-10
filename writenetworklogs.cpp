#include "writenetworklogs.h"
#include <QFile>
#include <QDate>
#include <QTime>

#include "Exceptions/FileOpenException.h"
#include "Exceptions/FileNotFoundException.h"
#include "Exceptions/FileWriteException.h"

WriteNetworkLogs::WriteNetworkLogs(QObject *parent)
    : QObject{parent}
{}

void WriteNetworkLogs::deviceChangeLog(const QString &device_name, const bool &isOnline, const double &latency, const QString &file_name){
    try{
        QFile file(file_name);

        if(!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)){
            throw FileOpenException(file_name, file.errorString());
        }


        QTextStream stream(&file);

        QDate day_date = QDate::currentDate();
        QTime time = QTime::currentTime();

        QString deviceStatus = (isOnline == true)? "ONLINE" : "OFFLINE";

        if(isOnline){
            stream<<device_name<<"  "<< deviceStatus << "  " << day_date.toString("yyyy-MM-dd") <<"  "<< time.toString("HH:mm:ss")<<" [LATENCT] is: "<<latency<<"\r\n";
        }
        else{
            stream<<device_name<<"  "<< deviceStatus << "  " << day_date.toString("yyyy-MM-dd") <<"  "<< time.toString("HH:mm:ss")<<"\r\n";
        }

        if(stream.status() != QTextStream::Ok){
            throw FileWriteException(file_name, file.errorString());
        }
    }
    catch(FileWriteException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
    }
    catch(...){
        qCritical()<<"Unknown Error";
    }
}


void WriteNetworkLogs::deviceAlert(const QString &device_name, const QString &ip, const int &failCount, const QString &file_name){
    try{
        QFile file(file_name);

        if(!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)){
            throw FileOpenException(file_name, file.errorString());
        }


        QTextStream stream(&file);

        stream<<"[ALERT] the device"<<device_name<<" with IP_Address "<< ip << " \r\nfailed to Connect for: "<<failCount<<"\r\n";

        if(stream.status() != QTextStream::Ok){
            throw FileWriteException(file_name, file.errorString());
        }
    }
    catch(FileWriteException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
    }
    catch(...){
        qCritical()<<"Unknown Error";
    }
}


void WriteNetworkLogs::deviceRecovery(const QString &device_name, const QString &ip, const double &latency_ms, const QString &file_name){
    try{
        QFile file(file_name);

        if(!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)){
            throw FileOpenException(file_name, file.errorString());
        }

        QTextStream stream(&file);

        stream<<"[RECOVERY] the device"<<device_name<<" with IP_Address "<< ip << " with latenct "<<latency_ms<<" ms"<<"\r\n";

        if(stream.status() != QTextStream::Ok){
            throw FileWriteException(file_name, file.errorString());
        }
    }
    catch(FileWriteException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
    }
    catch(...){
        qCritical()<<"Unknown Error";
    }
}

void WriteNetworkLogs::summaryMonitorLogs(const QString &fileName, const int &devices_number, const int &online_devices_number, const int &offline_devices_no, NetworkDevice* slowest_device)
{
    try{
        QFile file(fileName);
        if(!file.exists()){
            throw FileNotFoundException(fileName);
        }

        if(!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)){
            throw FileOpenException(fileName, file.errorString());
        }

        QTextStream stream(&file);
        if(slowest_device){
            stream<<"Total devices No. : "<<devices_number
                   <<" , Online devices No.: "<< online_devices_number
                   << " , Offline devices No.:  "<<offline_devices_no
                   <<" , The slowest device is: "<<slowest_device->deviceName()<<" wth IP: "<<slowest_device->IP_Address()<<"\r\n";
        }
        else{
            stream<<"Total devices No. : "<<devices_number
                   <<" , Online devices No.: "<< online_devices_number
                   << " , Offline devices No.:  "<<offline_devices_no<<"\r\n";
        }



        if(stream.status() != QTextStream::Ok){
            throw FileWriteException(fileName, file.errorString());
        }
    }
    catch(FileNotFoundException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
    }
    catch(FileOpenException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
    }
}



