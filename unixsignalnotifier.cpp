#include "unixsignalnotifier.h"

#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <csignal>
#include <QDebug>
#include<QCoreApplication>

int UnixSignalNotifier::sigIntFd[2];
int UnixSignalNotifier::sigtermFd[2];

UnixSignalNotifier::UnixSignalNotifier(QObject *parent)
    : QObject{parent}
{
    qInfo()<<this<<" Constructor "<<" UnixSignalNotifier, => "<<parent;
    if (::socketpair(AF_UNIX, SOCK_STREAM, 0, sigIntFd))
        qFatal("Couldn't create INT socketpair");

    if (::socketpair(AF_UNIX, SOCK_STREAM, 0, sigtermFd))
        qFatal("Couldn't create TERM socketpair");
    snInt = new QSocketNotifier(sigIntFd[1], QSocketNotifier::Read, this);
    //connect(snInt, SIGNAL(activated(QSocketDescriptor)), this, SLOT(handleSigInt()));
    connect(snInt, &QSocketNotifier::activated, this, &UnixSignalNotifier::handleSigInt);
    snTerm = new QSocketNotifier(sigtermFd[1], QSocketNotifier::Read, this);
    // connect(snTerm, SIGNAL(activated(QSocketDescriptor)), this, SLOT(handleSigTerm()));
    connect(snTerm, &QSocketNotifier::activated, this, &UnixSignalNotifier::handleSigTerm);
}

UnixSignalNotifier::~UnixSignalNotifier(){
   qInfo()<<this<<" Destructor "<<" NetworkMonitor => "<<parent();
}

void UnixSignalNotifier::intSignalHandler(int)
{
    char a = 1;
    ::write(sigIntFd[0], &a, sizeof(a));
}

void UnixSignalNotifier::termSignalHandler(int)
{
    char a = 1;
    ::write(sigtermFd[0], &a, sizeof(a));
}


void UnixSignalNotifier::handleSigTerm()
{
    snTerm->setEnabled(false);
    char tmp;
    ::read(sigtermFd[1], &tmp, sizeof(tmp));

    QCoreApplication::quit();

    snTerm->setEnabled(true);
}
void UnixSignalNotifier::consoleInput(const QString &message) {
    qDebug()<<"****TERMINAL: "<<message;
}

void UnixSignalNotifier::handleSigInt()
{

    snInt->setEnabled(false);
    char tmp;
    ::read(sigIntFd[1], &tmp, sizeof(tmp));

    QCoreApplication::quit();

    snInt->setEnabled(true);

}

