#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include <string>

class Bluetooth
{
public:
    Bluetooth(const std::string& device, int baudrate);
    ~Bluetooth();
    int readByte();

private:
    int fd;
};

#endif

/*
#ifndef BLUETOOTH_H
#define BLUETOOTH_H

class Bluetooth
{
public:
    Bluetooth(const char* device, int baud);
    ~Bluetooth();
    int readByte();

private:
    int serialPort;
};

#endif // BLUETOOTH_H
*/
