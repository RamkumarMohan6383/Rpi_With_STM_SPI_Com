#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
//extern int  retryCount;
//extern int maxRetries;
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_clicked();

    int sendLedCommand(char cmd);

    int sendTemperatureRequest();
   // void sendPatientData();

   // void requestTemperature();

   // void logMessage(const QString &message);

    //void testSPIConnection();

   //void on_pushButton_2_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

   // void on_pushButton_4_clicked();

private:
    Ui::MainWindow *ui;

    int fd; // SPI device file descriptor
    // int sendLedCommand(char cmd);
    // bool sendLedCommand(char cmd, uint8_t channel);
     bool spiTransfer(const uint8_t *tx, uint8_t *rx, size_t len);
     int sendCommand(uint8_t led, uint16_t time_ms, uint8_t repeat);
     QTimer * tempTimer;
};

#endif // MAINWINDOW_H
