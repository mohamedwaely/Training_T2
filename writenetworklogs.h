#ifndef WRITENETWORKLOGS_H
#define WRITENETWORKLOGS_H

#include <QObject>

class WriteNetworkLogs : public QObject
{
    Q_OBJECT
public:
    explicit WriteNetworkLogs(QObject *parent = nullptr);

    static void Write_Logs(const QString &device_name, const QString &status, const QString &file_name);

signals:
};

#endif // WRITENETWORKLOGS_H
