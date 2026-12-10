#include <QCoreApplication>
#include <QTimer>
#include <QDebug>
#include <QList>
#include <QFile>
#include <QDebug>
#include <QObject>
#include <QHostAddress>
#include <csignal>

#include "networkdevice.h"
#include "networkmonitor.h"
#include "Exceptions/FileOpenException.h"
#include "Exceptions/FileNotFoundException.h"
#include "Exceptions/FileEmptyException.h"
#include "Exceptions/FileNotValidException.h"

using namespace std;

QList<NetworkDevice*> read_devices(const QString &fileName){

    QFile file(fileName);
    if(!file.exists()){
        throw FileNotFoundException(fileName);
    }
    if(!file.open(QIODevice::ReadOnly)){
        throw FileOpenException(fileName, file.errorString());
    }
    if (file.size() == 0)
        throw FileEmptyException(fileName);

    QTextStream txt_stream(&file);


    QList<NetworkDevice*> devices;
    long line_no_couter=0;

    while(!txt_stream.atEnd()){
        try{
            QString line = txt_stream.readLine();
            line_no_couter++;
            if(line.startsWith(QChar('#')) || line.trimmed().isEmpty()){
                continue;
            }
            auto parts = line.split(',');
            if(parts.size()!=2){
                throw FileNotValidException(fileName);
            }
            bool valid_IP_Address = NetworkMonitor::IPAddressValidity(parts.last());
            if(!valid_IP_Address){
                throw FileNotValidException(fileName, line_no_couter, parts.last());
            }
            if(valid_IP_Address){
                qInfo()<<parts.first()<<" IP is Valid";
            }


            //qInfo() << "Device Name:" << parts.first() << "With IP:" << parts.last();
            devices.append(new NetworkDevice(parts[0], parts[1]));

        }
        catch(FileException &ex){
            qCritical()<<"ERROR: "<<ex.Message();
        }
    }

    file.close();
    return devices;

}

void setParent_Devices(QList<NetworkDevice*> &devices, NetworkMonitor *parentMonitor){
    for(auto i=0;i<devices.size();++i){
        NetworkDevice *nd=devices.at(i);
        nd->setParent(parentMonitor);
        //QObject::connect(nd, &NetworkDevice::statusChanged, parentMonitor, &NetworkMonitor::onDeviceStatusChanged);
    }
}

// void change_device_status(QList<NetworkDevice*> &devices){
//     for(auto i=0;i<devices.size();++i){

//         if(i%2==0){
//             devices[i]->doStatusChange(false);
//         }
//         else continue;
//     }
// }

void sigHandler(int)
{
    QCoreApplication::quit();
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    std::signal(SIGINT,  sigHandler);
    std::signal(SIGTERM, sigHandler);


    QList<NetworkDevice*> devices;
    NetworkMonitor monitor(&a);


    try{
        devices = read_devices("devices_data_file.txt");

    }
    catch(FileException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
        return 1;
    }


    setParent_Devices(devices, &monitor);

    monitor.set_M_devices(devices);
    monitor.FileChangesWatcher("devices_data_file.txt");

    QTimer *timer=new QTimer(&a);

    QTimer::connect(timer, &QTimer::timeout, &monitor, &NetworkMonitor::IP_Activity_Checker);

    timer->start(5000);

    //QTimer::singleShot(20000, &a, &QCoreApplication::quit);

    //change_device_status(devices);
    //QTimer::singleShot(4000, &a, &QCoreApplication::quit);


    return QCoreApplication::exec();
}
