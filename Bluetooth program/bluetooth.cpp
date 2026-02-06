#include "bluetooth.h"
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <stdexcept>

Bluetooth::Bluetooth(const std::string& device, int baudrate)
{
    fd = open(device.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1)
    {
        throw std::runtime_error("Unable to open Bluetooth device");
    }

    struct termios options;
    tcgetattr(fd, &options);
    cfsetispeed(&options, baudrate);
    cfsetospeed(&options, baudrate);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    tcsetattr(fd, TCSANOW, &options);
}

Bluetooth::~Bluetooth()
{
    close(fd);
}

int Bluetooth::readByte()
{
    unsigned char byte;
    int n = read(fd, &byte, 1);
    return (n == 1) ? byte : -1;
}

/*
#include "bluetooth.h"
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>

Bluetooth::Bluetooth(const char* device, int baud)
{
    serialPort = open(device, O_RDWR | O_NOCTTY | O_NDELAY);
    if (serialPort == -1)
    {
        perror("Unable to open Bluetooth device");
    }
    else
    {
        struct termios options;
        tcgetattr(serialPort, &options);
        cfsetispeed(&options, baud);
        cfsetospeed(&options, baud);
        options.c_cflag |= (CLOCAL | CREAD);
        options.c_cflag &= ~PARENB;
        options.c_cflag &= ~CSTOPB;
        options.c_cflag &= ~CSIZE;
        options.c_cflag |= CS8;
        tcsetattr(serialPort, TCSANOW, &options);
    }
}

Bluetooth::~Bluetooth()
{
    close(serialPort);
}

int Bluetooth::readByte()
{
    unsigned char byte;
    int n = read(serialPort, &byte, 1);
    if (n < 0)
    {
        return -1;
    }
    else if (n == 0)
    {
        return -1;
    }
    else
    {
        return byte;
    }
}
*/
