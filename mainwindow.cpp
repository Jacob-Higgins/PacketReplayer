#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "zmqmanager.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //Create Instance of ZmqManager Class with MainWindow object parent on startup - could later change to be triggered by button press rather than startup
    m_zmqManager = new ZmqManager(this);

    //setup all signals and slots- note to work all methods used in connections need to be declared in mainwindow.h
    setupSignalsSlots();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onMessageReceived(const QByteArray &message, const QDateTime &receivedAt)
{
    //for now we just qDebug the message to confirm that we have recieved it and it can trvael between threads and objects to MainWindow
    qDebug().noquote() << receivedAt.toString(Qt::ISODateWithMs) << "| Received" << message.size() << "bytes:" << message.toHex(' ');

    //for now we will just store the last received message in m_lastReceivedMessage, and then enable the relayButton
    m_lastReceivedMessage = message;
    ui->replayButton->setEnabled(true);
}

void MainWindow::replayLastReceivedMessage()
{
    //slot called when button replay button is clicked.
    if (m_lastReceivedMessage.isEmpty())
    {
        qWarning() << "No message available to replay";
        return;
    }

    //take the last message, and call the sendMessage public slot from ZmqManager
    qDebug() << "Replay requested";
    m_zmqManager->sendMessage(m_lastReceivedMessage);

}

void MainWindow::setupSignalsSlots()
{
    connect(m_zmqManager, &ZmqManager::messageReceived,this, &MainWindow::onMessageReceived);

    connect(ui->replayButton, &QPushButton::clicked, this, &MainWindow::replayLastReceivedMessage);
}
