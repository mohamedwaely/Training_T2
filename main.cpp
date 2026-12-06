#include <QCoreApplication>
#include <QTimer>
#include <QDebug>
#include <QList>
#include <QFile>
#include <QDebug>
#include <QObject>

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
    // QString data = txt_stream.readAll();
    // if(data.length()==0){
    //     throw FileEmptyException(fileName);
    // }

    QList<NetworkDevice*> devices;

    while(!txt_stream.atEnd()){
        QString line = txt_stream.readLine();
        if(line.startsWith(QChar('#')) || line.trimmed().isEmpty()){
            continue;
        }
        auto parts = line.split(',');
        if(parts.size()!=2){
            throw FileNotValidException(fileName);
        }
        //qInfo() << "Device Name:" << parts.first() << "With IP:" << parts.last();
        devices.append(new NetworkDevice(parts[0], parts[1]));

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

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QList<NetworkDevice*> devices;


    try{
        devices = read_devices("devices_data_file.txt");

    }
    catch(FileException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
        return 1;
    }


    NetworkMonitor monitor(&a);

    setParent_Devices(devices, &monitor);

    monitor.set_M_devices(devices);

    QTimer *timer=new QTimer(&a);

    QTimer::connect(timer, &QTimer::timeout, &monitor, &NetworkMonitor::IP_Activity_Checker);

    timer->start(5000);

    QTimer::singleShot(20000, &a, &QCoreApplication::quit);

    //change_device_status(devices);
    //QTimer::singleShot(4000, &a, &QCoreApplication::quit);


    return QCoreApplication::exec();
}
