#include "zmqworker.h"
#include <QDebug>
#include <QThread>
#include <zmq.hpp>

ZmqWorker::ZmqWorker(QObject *parent)
    : QObject{parent}
{
    qDebug() << "ZmqWorker created in thread " << QThread::currentThread() ;
}

ZmqWorker::~ZmqWorker()
{
    qDebug() << "ZmqWorker destroyed";
}

void ZmqWorker::start()
{
    qDebug() << "ZmqWorker started in thread " << QThread::currentThread();
    int major;
    int minor;
    int patch;
    zmq_version(&major, &minor, &patch);

    qDebug().nospace() << "ZMQ version: " << major << "." << minor << "." << patch;

}
