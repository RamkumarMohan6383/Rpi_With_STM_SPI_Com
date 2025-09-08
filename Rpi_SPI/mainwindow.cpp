#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <cstring>
#include <QThread>
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
    ui(new Ui::MainWindow),
    fd(-1) // init fd
{ ui->setupUi(this);
    const char *device = "/dev/spidev0.0";
    fd = open(device, O_RDWR);
    if (fd < 0)
    {
        qDebug() << "Failed to open SPI device";
        return;
    }
    uint8_t mode = SPI_MODE_0;
    uint32_t speed = 500000;
    ioctl(fd, SPI_IOC_WR_MODE, &mode);
    ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);
    // 🔹 Create timer for periodic temperature requests
    tempTimer = new QTimer(this);
    connect(tempTimer, &QTimer::timeout, this, &MainWindow::sendTemperatureRequest);
    tempTimer->start(1000); // every 1 second
}
MainWindow::~MainWindow()
{
    if (fd >= 0) ::close(fd);
    delete ui;
}
int MainWindow::sendTemperatureRequest()
{
    uint8_t tx[6] = {0x01,0,0,0,0,0};
    uint8_t rx[6] = {0};
    struct spi_ioc_transfer tr{};
    tr.tx_buf = (unsigned long)tx;
    tr.rx_buf = (unsigned long)rx;
    tr.len = sizeof(tx);
    tr.speed_hz = 500000;
    tr.bits_per_word = 8;
    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tr) < 0)
    {
        qDebug() << "SPI temp request failed"; return -1;
    }
    if (rx[0] == 0xAA && rx[3] == 0x55)
    {

        uint16_t temp = rx[1] | (rx[2] << 8);
        qDebug() << "Temperature =" << temp;
    }
    return 0;
}
/*
int MainWindow::sendLedCommand(char cmd)
{
    tempTimer->stop();

    uint8_t tx[6] = { (uint8_t)cmd, 0,0,0,0,0 };
    uint8_t rx[6] = {0};

    struct spi_ioc_transfer tr{};
    tr.tx_buf = (unsigned long)tx;
    tr.rx_buf = (unsigned long)rx;
    tr.len = sizeof(tx);
    tr.speed_hz = 500000;
    tr.bits_per_word = 8;

    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tr) < 0) {
        qDebug() << "SPI LED cmd failed";
        return -1;
    }

    // Parse ACK
    if (rx[0] == 0xAC && rx[1] == 'A' && rx[2] == 'C' && rx[3] == 'K') {
        qDebug() << "ACK for command" << QChar(rx[4]);
    } else {
        qDebug() << "Unexpected response:" << QByteArray((char*)rx, sizeof(rx)).toHex();
    }

    tempTimer->start(1000);
    return 0;
}
*/
int MainWindow::sendLedCommand(char cmd)
{
    tempTimer->stop();

    uint8_t tx[6] = { (uint8_t)cmd, 0,0,0,0,0 };
    uint8_t rx[6] = {0};

    struct spi_ioc_transfer tr{};
    tr.tx_buf = (unsigned long)tx;
    tr.rx_buf = (unsigned long)rx;
    tr.len = sizeof(tx);
    tr.speed_hz = 500000;
    tr.bits_per_word = 8;

    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tr) < 0) {
        qDebug() << "SPI LED cmd failed";
        return -1;
    }

    // The ACK we just received corresponds to the PREVIOUS command
    if (rx[0] == 0xAC && rx[1] == 'A' && rx[2] == 'C' && rx[3] == 'K') {
        qDebug() << "ACK received (for previous command):" << QChar(rx[4]);
    } else if (rx[0] == 0xAA && rx[3] == 0x55) {
        uint16_t temp = rx[1] | (rx[2] << 8);
        qDebug() << "Temperature =" << temp;
    } else {
        qDebug() << "No valid response this round:" << QByteArray((char*)rx, sizeof(rx)).toHex();
    }

    tempTimer->start(1000);
    return 0;
}
/*

int MainWindow::sendCommand(uint8_t led, uint16_t time_ms, uint8_t repeat)
{
    uint8_t tx[6]; tx[0] = 0xAA; // Start
    tx[1] = led; // LED value
    tx[2] = time_ms & 0xFF; // Time LSB
    tx[3] = (time_ms >> 8) & 0xFF; //w Time MSB
    tx[4] = repeat; // Repeat
    tx[5] = 0x55; // End
    uint8_t rx[6] = {0};
    struct spi_ioc_transfer tr;
    memset(&tr, 0, sizeof(tr));
    tr.tx_buf = (unsigned long)tx;
    tr.rx_buf = (unsigned long)rx;
    tr.len = sizeof(tx);
    tr.speed_hz = 500000;
    tr.bits_per_word = 8;
    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tr) < 0)
    {
        qDebug() << "SPI transfer failed";
        return -1;
    }
    qDebug() << "Sent:" << QByteArray((char*)tx, sizeof(tx)).toHex();
    qDebug() << "Received:" << QByteArray((char*)rx, sizeof(rx)).toHex();
    return 0;
}*/

void MainWindow::on_pushButton_clicked()
{ //tempTimer->stop();
    sendLedCommand('A'); // LED ON
}

void MainWindow::on_pushButton_2_clicked()
{ // tempTimer->stop();
    sendLedCommand('B'); // LED OFF
}

void MainWindow::on_pushButton_3_clicked()
{ // tempTimer->stop();
    sendLedCommand('C'); // LED ON & OFF
}
