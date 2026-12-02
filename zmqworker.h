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

class ZmqWorker : public QObject
{
    Q_OBJECT
public:
    explicit ZmqWorker(QObject *parent = nullptr);
    ~ZmqWorker() override;

public slots:
    void start();

signals:
};

#endif // ZMQWORKER_H
