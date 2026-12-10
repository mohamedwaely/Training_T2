#ifndef NETWORKDEVICE_H
#define NETWORKDEVICE_H

#include <QObject>

class NetworkDevice : public QObject
{
    Q_OBJECT
public:
    explicit NetworkDevice(QString device_name, QString IP, QObject *parent = nullptr);
    virtual ~NetworkDevice();

    void doStatusChange(bool status);
    void recordPingResults(QString device_name, QString ip, bool status, double latency_ms);

    QString deviceName(){
        return this->device_name;
    }

    QString IP_Address(){
        return this->IP;
    }

    void set_IP(const QString &ip){
        this->IP=ip;
    }

    bool Is_Online(){
        return this->isOnline;
    }

    int getConsecutiveFailures(){
        return this->consecutiveFailures;
    }

    int getSuccessCount(){
        return this->successCount;
    }


    double getTtalLatency(){
        return this->totalLatency;
    }

    double getAvgLatenct(){
        if(successCount){
            return (totalLatency/successCount);
        }
        return 0;
    }

    double getMaxLatency(){
        return this->maxLatency;
    }
    double getLatency(){
        return latency_MS;
    }


signals:
    void statusChanged(QString deviceName, bool isOnline, double latency);
    void deviceDownAlert(QString deviceName, QString ip, int failCount);
    void deviceRecovory(QString deviceName,QString ip, double latenct_ms);

private:
    QString device_name, IP;
    bool isOnline=false;
    int consecutiveFailures = 0;
    int successCount =0;
    double totalLatency=0;
    double maxLatency=0;
    double latency_MS=0;
};

#endif // NETWORKDEVICE_H
