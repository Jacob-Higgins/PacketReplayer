#ifndef ZMQWORKER_H
#define ZMQWORKER_H

// This is what is responsible for doing the ZMQ communication.
//It creates and manages ZMQ contexts/ resources
//It creates and configures both incoming and outgoing sockets
//It chekls for messages from GNURadio Receive script's ZMQ Message PUSH block
//It transmits packets from main application to GNUradio Replay script's ZMQ Message PULL block
//It should also have some error reporting capability
//Use a QTimer to periodically check for incoming packets without blocking the whole thread

#include <QObject>
#include <zmq.hpp>
#include <memory>
#include <QByteArray>
#include <QDateTime>

//forward class declarations
class QTimer;

class ZmqWorker : public QObject
{
    Q_OBJECT
public:
    explicit ZmqWorker(QObject *parent = nullptr);
    ~ZmqWorker() override;

public slots:
    void start();
    void sendMessage(const QByteArray &message);

private slots:
    void pollMessages();

signals:
    void messageReceived(const QByteArray &message, const QDateTime &receivedAt);// signal to send recieved data from pullSocket to slot in the main thread

private:
    //ZMQ Context
    std::unique_ptr<zmq::context_t> m_context;// using C++ smart pointer rather than Qt objects so that creation of m_context can be delayed until worker instance is moved to worker thread
    //PULL Socket
    std::unique_ptr<zmq::socket_t> m_pullSocket;// again a C++ smart pointer for the creation of the pull socket
    //QTimer for PULL socket
    QTimer *m_pollTimer = nullptr; //QTimer is a QObject and can hence be owned by ZmqWorker
    //PUSH Socket
    std::unique_ptr<zmq::socket_t> m_pushSocket;// a C++ smart pointer for the creation of the push socket

    void setupPullSocket();
    void setupPushSocket();
    void setupPollingTimer();
};

#endif // ZMQWORKER_H
