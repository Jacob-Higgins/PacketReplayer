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
}

void MainWindow::setupSignalsSlots()
{
    connect(m_zmqManager, &ZmqManager::messageReceived,this, &MainWindow::onMessageReceived);
}
