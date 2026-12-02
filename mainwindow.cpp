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
}

MainWindow::~MainWindow()
{
    delete ui;
}
