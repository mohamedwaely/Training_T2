#include "consolereader.h"
#include "unistd.h"
#include <QTextStream>

ConsoleReader::ConsoleReader(QObject *parent)
    : QObject{parent}, notifier(STDIN_FILENO, QSocketNotifier::Read)
{
    connect(&notifier, &QSocketNotifier::activated, this, &ConsoleReader::consoleMessage);
}

void ConsoleReader::consoleMessage()
{
    QTextStream qin(stdin);
    QString line = qin.readLine();
    if(line == "pause"){
        emit pause();
    }
    else if(line == "resume"){
        emit resume();
    }
    else if(line == "status"){
        emit status();
    }
    else if(line=="quit"){
        emit quit();
    }
}
