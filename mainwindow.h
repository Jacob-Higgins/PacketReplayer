#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDateTime>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

//Forward Class Declarations
class ZmqManager;

//This Class Declaration
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

signals:

private slots:
    void onMessageReceived(const QByteArray &message, const QDateTime &receivedAt);
    void replayLastReceivedMessage();

private:
    Ui::MainWindow *ui;
    ZmqManager *m_zmqManager = nullptr;
    QByteArray m_lastReceivedMessage;

    void setupSignalsSlots();
};
#endif // MAINWINDOW_H
