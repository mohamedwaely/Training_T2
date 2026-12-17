#ifndef NETWORKMONITOR_H
#define NETWORKMONITOR_H

#include <QObject>
#include <QDebug>
#include <QProcess>
#include <QFileSystemWatcher>
#include <QFileInfo>
#include <QThread>
#include "networkdevice.h"
#include <pingworker.h>
#include <QTimer>

class NetworkMonitor : public QObject
{
    Q_OBJECT
public:
    explicit NetworkMonitor(QObject *parent = nullptr);
    virtual ~NetworkMonitor();

    void Write_Network_Logs(QString &device_name, QString &status, const QString &fileName);
    void FileChangesWatcher(const QString &path);
    static bool IPAddressValidity(QString &IP_Address);
    void connectDevices(NetworkDevice *new_dev);
    void copyFile(const QString &source, const QString &des);
    double TXT_file_size_KB(const QString &fileName);
    int online_devices_no();
    int offline_devices_no();
    int current_cycle_no();
    int devices_no();
    // void summary_console_log();
    NetworkDevice* slowest_device();

    PingWorker Worker;
    QThread PingWorkerThread;

signals:
    void pingWorkerSignal(const QList<NetworkDevice*> &m_devices);

public slots:
    void onDeviceStatusChanged(QString device_name, bool isOnline, double latenct);
    void onDeviceAlert(QString deviceName, QString ip, int failCount);
    void onDeviceRecovery(QString deviceName, QString ip, double latenct_ms);
    void onFileChanged(const QString &path);
    void summary_console_log();

    void pause();
    void resume();
    void status();
    void raiseSIGINT();

    void IP_Activity_Checker();

    void set_M_devices(QList<NetworkDevice*> devices){
        this->m_devices=devices;
        for (NetworkDevice *device : m_devices) {
            connectDevices(device);
        }
    }
private:
    QList<NetworkDevice*>m_devices;
    QFileSystemWatcher watcher;
    QString confg_path;
    QMap<QString,QPair<QString,long>> n_devices;
    int cycle_counter=0;

    QTimer *timer=new QTimer(this);


};

#endif // NETWORKMONITOR_H
