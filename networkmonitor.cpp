#include "networkmonitor.h"

#include <QDebug>
#include <QFile>
#include <QDate>
#include <QTimer>
#include <QHostAddress>
#include <QPointer>
#include <QSharedPointer>
#include <csignal>

#include <writenetworklogs.h>
#include "Exceptions/FileOpenException.h"
#include "Exceptions/FileNotFoundException.h"
#include "Exceptions/FileEmptyException.h"
#include "Exceptions/FileNotValidException.h"
#include <pingworker.h>

NetworkMonitor::NetworkMonitor(QObject *parent)
    : QObject{parent}
{
    qInfo()<<this<<" Constructor "<<" NetworkMonitor => "<<parent;

    connect(timer, &QTimer::timeout, this, &NetworkMonitor::IP_Activity_Checker);
    timer->start(5000);

    PingWorkerThread.setObjectName("Worker Thread");
    Worker.moveToThread(&PingWorkerThread);

    QObject::connect(this, &NetworkMonitor::pingWorkerSignal, &Worker, &PingWorker::doPinging, Qt::QueuedConnection);

    PingWorkerThread.start();


}

NetworkMonitor::~NetworkMonitor(){
    qInfo()<<this<<" Destructor "<<" NetworkMonitor => "<<parent();

    PingWorkerThread.quit();
    PingWorkerThread.wait();

    qDeleteAll(m_devices.begin(), m_devices.end());
    m_devices.clear();

}

bool NetworkMonitor::IPAddressValidity(QString &IP_Address){
    if(IP_Address.count('.') != 3){
        return false;
    }

    QHostAddress host_address;
    bool is_valid = host_address.setAddress(IP_Address.trimmed()) && host_address.protocol() == QAbstractSocket::IPv4Protocol;
    return is_valid;
}

void NetworkMonitor::connectDevices(NetworkDevice *new_dev)
{
    connect(new_dev, &NetworkDevice::statusChanged,this, &NetworkMonitor::onDeviceStatusChanged);
    connect(new_dev,&NetworkDevice::deviceDownAlert,this,&NetworkMonitor::onDeviceAlert);
    connect(new_dev,&NetworkDevice::deviceRecovory,this,&NetworkMonitor::onDeviceRecovery);
}

void NetworkMonitor::onFileChanged(const QString &path){
    qInfo()<<QThread::currentThread();
    try{

        QFile file(path);
        if (!file.exists())
            throw FileNotFoundException(path);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            throw FileOpenException(path, file.errorString());
        if (file.size() == 0)
            throw FileEmptyException(path);

        if(!watcher.files().contains(path))
            watcher.addPath(path);

        n_devices.clear();

        QTextStream stream(&file);

        long line_no_couter=-1;

        while(!stream.atEnd()){
            QString line = stream.readLine();
            ++line_no_couter;
            if(line.startsWith(QChar('#')) || line.trimmed().isEmpty()){
                continue;
            }
            auto parts = line.split(',');
            if(parts.size()!=2){
                throw FileNotValidException(path);
            }
            bool valid_IP_Address = IPAddressValidity(parts.last());
            if(valid_IP_Address){
                qInfo()<<parts.first()<<" IP is Valid";
            }

            n_devices.insert(parts[0], {parts[1], line_no_couter});

        }

        QMutexLocker locker(&Worker.devicesMutex); // lock

        foreach (auto *dev, m_devices) {
            if(n_devices.contains(dev->deviceName())){
                dev->set_IP(n_devices[dev->deviceName()].first);
                n_devices.remove(dev->deviceName());
            }
            else{
                continue;
            }
        }

        for (auto it=n_devices.begin(); it != n_devices.end(); ++it) {
            QString dev_name=it.key();
            QString ip=n_devices[dev_name].first;
            NetworkDevice *dev = new NetworkDevice(dev_name, ip, this);

            int inx=n_devices[dev_name].second;
            if(inx>=m_devices.size()){
                m_devices.append(dev);
            }
            else{
                m_devices.insert(inx, dev);
            }
            connectDevices(dev);

        }

    }
    catch(FileException &ex){
        qWarning()<<"ERROR: "<<ex.Message();
        return;
    }
}

void NetworkMonitor::pause() {
    timer->stop();
}

void NetworkMonitor::resume() {
    timer->start();
}

void NetworkMonitor::status() {
    qDebug()<<"hello, from status...";
}

void NetworkMonitor::raiseSIGINT()
{
    std::raise(SIGINT);
}

void NetworkMonitor::FileChangesWatcher(const QString &path){
    confg_path = QFileInfo(path).absoluteFilePath();

    connect(&watcher, &QFileSystemWatcher::fileChanged, this, &NetworkMonitor::onFileChanged);

    try{
        if(watcher.addPath(confg_path)){
            qInfo() << "[watching] file" << confg_path;
        }
        else{
            throw FileNotFoundException(path);
        }
    }
    catch(FileException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
    }
}


void NetworkMonitor::onDeviceStatusChanged(QString device_name, bool isOnline, double latency){
    QString STATUS = (isOnline == true)? "ONLINE" : "OFFLINE";

    qInfo()<<"The Device that holds name: "<< device_name<<" is CHANGED to: "<< STATUS<<" with latenct: "<<latency<<"\r\n";
    WriteNetworkLogs::deviceChangeLog(device_name, isOnline,latency, "network_log.txt");
}

void NetworkMonitor::onDeviceAlert(QString deviceName, QString ip, int failCount){
    qWarning().noquote()<<QString("[ALERT] the device %1 with IP_Address %2 \r\n failed to connect for %3 Consecutive Times.").arg(deviceName).arg(ip).arg(failCount);
    WriteNetworkLogs::deviceAlert(deviceName,ip,failCount,"network_log.txt");
}

void NetworkMonitor::onDeviceRecovery(QString deviceName, QString ip, double latenct_ms){
    qInfo()<<QString("[RECOVERY] the device %1 with IP_Address %2 with latency %3 .").arg(deviceName).arg(ip).arg(latenct_ms);
    WriteNetworkLogs::deviceRecovery(deviceName,ip,latenct_ms,"network_log.txt");
}

double NetworkMonitor::TXT_file_size_KB(const QString &fileName){
    QFile file(fileName);
    double size_in_KB=0;
    try{

        if(file.exists()){
            qint64 size_in_Bytes=file.size();
            size_in_KB = size_in_Bytes/1000.0;
        }
        else {
            throw FileNotFoundException(fileName);
        }
        return size_in_KB;
    }
    catch (FileException &ex){
        qCritical()<<"ERROR: "<<ex.Message();
    }
}

int NetworkMonitor::online_devices_no()
{
    int c=0;
    foreach (auto *dev, m_devices) {

        if(dev->Is_Online()){
            c++;
        }
    }
    return c;
}

int NetworkMonitor::offline_devices_no()
{

    return (devices_no() - online_devices_no());

}

int NetworkMonitor::current_cycle_no()
{
    return cycle_counter;
}

int NetworkMonitor::devices_no()
{
    return m_devices.size();
}

void NetworkMonitor::summary_console_log()
{
    NetworkDevice *slowest_dev=slowest_device();
    if(slowest_dev){
        qInfo()<<"Total No. of devices: "<<devices_no()<<"\r\n"
                <<"The Online count: "<<online_devices_no()<<"\r\n"
                <<"and the Offline count: "<<offline_devices_no()<<"\r\n"
                <<", and the sloest device: "<<slowest_dev->deviceName()<<" with IP"<< slowest_dev->IP_Address();
    }
    else{
        qInfo()<<"Total No. of devices: "<<devices_no()<<"\r\n"
                <<"The Online count: "<<online_devices_no()<<"\r\n"
                <<"and the Offline count: "<<offline_devices_no()<<"\r\n";
    }

}

NetworkDevice *NetworkMonitor::slowest_device()
{
    NetworkDevice *slowest_device=nullptr;
    double max_latency=0;

    foreach (auto *dev, m_devices) {
        if(dev->getMaxLatency() > max_latency){
            max_latency=dev->getMaxLatency();
            slowest_device=dev;
        }
        else continue;
    }

    return slowest_device;
}

void NetworkMonitor::copyFile(const QString &source, const QString &des){
    QFile source_file(source);
    if(QFile::exists(des)){
        QFile::remove(des);
    }

    try{
        if(QFile::copy(source, des)){
            qInfo()<<source<<" file copied Successfully to "<<des;
            try{
                if(source_file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
                    source_file.close();
                }
                else{
                    throw FileOpenException(source, source_file.errorString());
                }
            }
            catch(FileException &ex){
                qCritical()<<"ERROR: "<<ex.Message();
            }
        }
        else{
            throw std::runtime_error("Not able to copy");
        }

    }
    // catch(FileException &ex){
    //     qWarning()<<"ERROR: "<<ex.Message();
    // }
    catch(...){
        qCritical()<<"Unknown Error";
    }
}

void NetworkMonitor::IP_Activity_Checker(){
    qInfo() << "--------------- SCAN CYCLE ----------";
    ++cycle_counter;

    if(TXT_file_size_KB("network_log.txt") >= 50){
        copyFile("network_log.txt", "network_log_old.txt");
    }


    emit pingWorkerSignal(this->m_devices);

    // for (NetworkDevice *device : std::as_const(m_devices)) {
    //     if(TXT_file_size_KB("network_log.txt") >= 50){
    //         copyFile("network_log.txt", "network_log_old.txt");
    //     }
    //     if (!device) continue;

    //     const QString pingedName = device->deviceName();
    //     const QString pingedIp   = device->IP_Address();

    //     NetworkDevice* dev(device);

    //     QProcess *pingprocess = new QProcess(this);
    //     connect(pingprocess, &QProcess::finished, this,
    //             [=](int exitCode, QProcess::ExitStatus exitStatus){
    //                 bool active = false;
    //                 double latency = 0;

    //                 if (exitStatus == QProcess::NormalExit && exitCode == 0) {
    //                     const QString out = QString::fromLocal8Bit(pingprocess->readAllStandardOutput());
    //                     const int pos = out.indexOf("time=");
    //                     if (pos != -1) {
    //                         const int start = pos + 5;
    //                         const int end = out.indexOf(' ', start);
    //                         bool ok = false;
    //                         const double val = out.mid(start, end - start).toDouble(&ok);
    //                         if (ok) { active = true; latency = val; }
    //                     }
    //                 }

    //                 if (dev && dev->deviceName() == pingedName && dev->IP_Address() == pingedIp) {
    //                     dev->recordPingResults(pingedName, pingedIp, active, latency);
    //                     dev->doStatusChange(active);
    //                 }
    //                 pingprocess->deleteLater();
    //             });

    //     pingprocess->start("ping", QStringList() << "-c" << "1" << pingedIp);
    //     QTimer::singleShot(2000, pingprocess, [=](){
    //         if (pingprocess->state() != QProcess::NotRunning)
    //             pingprocess->kill();
    //     });
    // }

    if(cycle_counter==3){
        // summary_console_log();
        WriteNetworkLogs::summaryMonitorLogs("monitor_summary.txt", devices_no(), online_devices_no(), offline_devices_no(), slowest_device());
        cycle_counter=0;
    }
}



