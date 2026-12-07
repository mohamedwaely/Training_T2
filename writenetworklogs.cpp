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

void WriteNetworkLogs::Write_Logs(const QString &device_name, const QString &status, const QString &file_name){
    try{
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



