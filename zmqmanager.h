#ifndef ZMQMANAGER_H
#define ZMQMANAGER_H

//Class for the interface between the main application and the ZMQ worker thread.
// It creates and shuts down the worker thread.
// It handles passing messages between the worker thread and the main application
// Transmission requests from application -> worker thread
// Forwarding received messages from the worker thread -> main application
// Doesn't itself access the ZMQ sockets
//
//Is not the QObject parent of ZmqWorker as that is on a different thread

#include <QObject>

//Forward Class declaration of ZmqWorker
class ZmqWorker;

class ZmqManager : public QObject
{
    Q_OBJECT
public:
    explicit ZmqManager(QObject *parent = nullptr);
    ~ZmqManager() override;

public slots:
    void sendMessage(const QByteArray &message);

signals:
    void messageReceived(const QByteArray &message, const QDateTime &receivedAt);// intermediate signal to forward same signal from ZmqWorker through to MainWindow
    void sendRequested(const QByteArray &message);

private:
    QThread *m_thread = nullptr;
    ZmqWorker *m_worker = nullptr;

    void setupSignalsSlots();

};

#endif // ZMQMANAGER_H
