#ifndef SERVO_CONTROL_H
#define SERVO_CONTROL_H

#include <wiringPi.h>
#include <softPwm.h>
#include <termios.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>

class ServoControl {
public:
    ServoControl(int pinDir, int pinSpeed);
    ~ServoControl();
    void initialize();
    void handleCommand(char command);
    void run();

private:
    int pinDir;
    int pinSpeed;
    int valueDir;
    int valueSpeed;
    int uart_fd;
    
    void digitalPotWriteDir(int value);
    void digitalPotWriteSpeed(int value);
    int setupUART(const char* device, int baud);
    char readUART();
};

#endif // SERVO_CONTROL_H
