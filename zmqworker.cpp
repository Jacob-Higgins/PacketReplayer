#include "zmqworker.h"
#include <QDebug>
#include <QThread>
#include <QTimer>
#include <QByteArray>

ZmqWorker::ZmqWorker(QObject *parent)
    : QObject{parent}
{
    qDebug() << "ZmqWorker created in thread " << QThread::currentThread() ;
}

ZmqWorker::~ZmqWorker()
{
    //stop poll timer first
    if (m_pollTimer)
    {
        m_pollTimer->stop();

        qDebug() << "ZMQ polling timer stopped";
    }


    //destroy the pull socket before destroying the ZMQ context
    if (m_pullSocket){
        qDebug() << "Destroying ZMQ PULL socket:" << m_pullSocket->handle();
        m_pullSocket.reset();
        qDebug() << "ZMQ PULL socket destroyed";
    }

    //destroy the push socket before destroying the ZMQ context
    if (m_pushSocket){
        qDebug() << "Destroying ZMQ PUSH socket:" << m_pushSocket->handle();
        m_pushSocket.reset();
        qDebug() << "ZMQ PUSH socket destroyed";
    }

    //need to destroy the ZMQ context after all socketsd closed (which runs it's own thread)
    if (m_context){
        qDebug() << "Destroying ZMQ context:" << m_context->handle();
        m_context.reset();// this destroys the object owned by m_context smart pointer
        qDebug() << "ZMQ context destroyed";
    }

    qDebug() << "ZmqWorker destroyed from thread " << QThread::currentThread() ;
}

void ZmqWorker::start()
{
    qDebug() << "ZmqWorker started in thread " << QThread::currentThread();

    //try creating a ZMQ context, and catch if we get an error signal
    try {
        m_context = std::make_unique<zmq::context_t>(1);// basically the same as the Qt way of creating the instance, where the 1 says we want 1 internal ZMQ I/O threads. This is a separate thread to our worker thread.
        qDebug() << "ZMQ context created: " << m_context->handle();
    }
    catch (const zmq::error_t &error) {
        qWarning() << "Failed to create ZMQ contect: " << error.what();

        return;
    }

    //if context creates sucessfully, then setup the pull and push socket
    setupPullSocket();
    setupPushSocket();
    //assuming the pullSocket gets created successfully, start polling
    if (m_pullSocket){
        setupPollingTimer();
    }

}

void ZmqWorker::sendMessage(const QByteArray &message)
{
    //catch error where message ready to send when no PUSH socket exists
    if (!m_pushSocket)
    {
        qWarning() << "ZMQ PUSH socket unavailable";
        return;// don't try to carry on
    }

    try
    {
        //try sending the message data to she PUSH socket (we are adding the data to the buffer of the m_pushSocket zmq variable)
        //result of that send, result is the number of bytes successfully queued to the socket
        auto result = m_pushSocket->send(zmq::buffer(message.constData(), message.size()),zmq::send_flags::dontwait);//send immediately and don't block thread if socket not available

        //so if result=0 then there has been some issue
        if (!result)
        {
            qWarning() << "ZMQ PUSH socket not ready to send";
            return;
        }

        //also qDebug what has been queued to the socket to send (in hex for readability)
        qDebug().noquote() << "ZMQ queued" << *result << "bytes:" << message.toHex(' ');
    }
    catch (const zmq::error_t &error)// catch errors from zmq library workings
    {
        qWarning() << "ZMQ send error:" << error.what();
    }
}

void ZmqWorker::pollMessages()
{
    //catch error where poll called when no PULL socket exists
    if (!m_pullSocket)
        return;

    try
    {
        for (int i = 0; i < 64; ++i) // 64 checks for messages per function call so allowed up to 64 messages at the sockey
        {
            zmq::message_t message;// create a message variable to grab data from socket

            auto result = m_pullSocket->recv(
                message, zmq::recv_flags::dontwait);

            //if no message,break as there's no point staying in this loop and we can stop checking for this QTimer call.
            if (!result)
                break;

            //now if we did receive some packet from the pullSocket, save the binary into rawMessage which is a Qt data type unlike the message variable which is a data type from the zmq library
            QByteArray rawMessage(
                static_cast<const char *>(message.data()),
                static_cast<qsizetype>(message.size()));

            //use signal-slot to do cross thread communication, this signal sends the data to a slot in Main Thread
            emit messageReceived(rawMessage,QDateTime::currentDateTimeUtc());
            //qDebug that the message is recieved by ZmqWorker, but save printout of data for MainWindow slot
            qDebug().noquote() << "Received data on ZmqWorker";
        }
    }
    catch (const zmq::error_t &error) // catch error messages generated from zmq library
    {
        qWarning() << "ZMQ receive error:" << error.what();

        m_pollTimer->stop();// if we are getting receive errors then we can stop the timer
    }
}

void ZmqWorker::setupPullSocket()
{
    try {
        //creating PULL socket
        m_pullSocket = std::make_unique<zmq::socket_t>(*m_context, zmq::socket_type::pull);
        m_pullSocket->set(zmq::sockopt::linger, 0);
        qDebug() << "ZMQ PULL socket created:" << m_pullSocket->handle();

        //connect up the socket to the desired address - LATER we will pass in this address from the UI
        m_pullSocket->connect("tcp://127.0.0.1:5223");
        qDebug() << "ZMQ PULL connection requested:" << "tcp://127.0.0.1:5223";
    }
    catch (const zmq::error_t &error) {
        m_pullSocket.reset();
        qWarning() << "Failed to initialise ZMQ PULL socket:" << error.what();
    }
}

void ZmqWorker::setupPushSocket()
{
    try
    {
        //creating PUSH socket
        m_pushSocket = std::make_unique<zmq::socket_t>(*m_context, zmq::socket_type::push);
        m_pushSocket->set(zmq::sockopt::linger, 0);
        qDebug() << "ZMQ PUSH socket created:" << m_pushSocket->handle();

        //Bind push socket to desired address - like PULL we can later make this a gui option.
        m_pushSocket->bind("tcp://127.0.0.1:5224");
        qDebug() << "ZMQ PUSH socket bound to:" << "tcp://127.0.0.1:5224";
    }
    catch (const zmq::error_t &error)
    {
        m_pushSocket.reset();
        qWarning() << "Failed to initialise ZMQ PUSH socket:" << error.what();
    }
}

void ZmqWorker::setupPollingTimer()
{
    //new Qtimer creation
    m_pollTimer = new QTimer(this);

    //connect this timer's timout signal to be the trigger for ZmqWorker's pollMessages slot to check for messages
    connect(m_pollTimer, &QTimer::timeout, this, &ZmqWorker::pollMessages);

    //timer has a 10msec timeout (i.e. checking time) to start with (no need for chrono accuracy)
    m_pollTimer->start(10);

    qDebug() << "ZMQ polling timer started";
}
