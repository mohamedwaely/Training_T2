#ifndef WRITENETWORKLOGS_H
#define WRITENETWORKLOGS_H

#include <QObject>
#include "networkdevice.h"

class WriteNetworkLogs : public QObject
{
    Q_OBJECT
public:
    explicit WriteNetworkLogs(QObject *parent = nullptr);

    static void Write_Logs(const QString &device_name, const QString &status, const QString &file_name);
    static void deviceChangeLog(const QString &device_name, const QString &status, const double &latency, const QString &file_name);
    static void deviceAlert(const QString &device_name, const QString &ip, const int &failCount, const QString &file_name);
    static void deviceRecovery(const QString &device_name, const QString &ip, const double &latency_ms, const QString &file_name);
    static void summaryMonitorLogs(const QString &fileName, const int &devices_number, const int &online_devices_number, const int &offline_devices_no, NetworkDevice* slowest_device);

signals:
};

#endif // WRITENETWORKLOGS_H
