#include "zmqmanager.h"
#include <QDebug>
#include <QThread>
#include "zmqworker.h"

ZmqManager::ZmqManager(QObject *parent)
    : QObject{parent}
{
    qDebug() << "ZmqManager Instance created";

    //create thread for ZmqWorker to move to
    m_thread = new QThread(this);
    m_thread->setObjectName("ZMQ Worker Thread");
    qDebug() <<"Worker thread created";

    //Create instance of ZmqWorker class with no parent as it will be in a different thread to ZmqManager
    m_worker = new ZmqWorker();
    //move instance to worker thread
    m_worker->moveToThread(m_thread);

    setupSignalsSlots();

    m_thread->start();
}

ZmqManager::~ZmqManager()
{
    //do not manually delete m_worker as it is destroyed by the finished() signal from m_thread (connected to m_worker deleteLater slot)
    m_thread->quit();
    m_thread->wait();

    qDebug() << "ZmqManager Instance destroyed";
}

void ZmqManager::sendMessage(const QByteArray &message)
{
    emit sendRequested(message);
}

void ZmqManager::setupSignalsSlots()
{
    connect(m_thread, &QThread::started, m_worker, &ZmqWorker::start);

    connect(m_thread, &QThread::finished, m_worker, &ZmqWorker::deleteLater);

    connect(m_worker, &ZmqWorker::messageReceived,this, &ZmqManager::messageReceived,Qt::QueuedConnection);

    connect(this, &ZmqManager::sendRequested, m_worker, &ZmqWorker::sendMessage, Qt::QueuedConnection);
}
