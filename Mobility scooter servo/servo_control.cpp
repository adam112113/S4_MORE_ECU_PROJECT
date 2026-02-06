#include "servo_control.h"

ServoControl::ServoControl(int pinDir, int pinSpeed) : pinDir(pinDir), pinSpeed(pinSpeed), valueDir(95), valueSpeed(90) {}

ServoControl::~ServoControl() {
    close(uart_fd);
}

void ServoControl::initialize() {
    // Initialize WiringPi and setup the servo pins for PWM
    wiringPiSetup();
    softPwmCreate(pinDir, 0, 200);
    softPwmCreate(pinSpeed, 0, 200);

    // Write initial values to servos
    digitalPotWriteDir(valueDir);
    digitalPotWriteSpeed(valueSpeed);

    // Setup UART communication
    uart_fd = setupUART("/dev/serial0", B9600);
    if (uart_fd == -1) {
        std::cerr << "Failed to open UART." << std::endl;
        exit(1);
    }
}

int ServoControl::setupUART(const char* device, int baud) {
    int fd = open(device, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) return -1;

    struct termios options;
    tcgetattr(fd, &options);
    options.c_cflag = baud | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &options);

    return fd;
}

char ServoControl::readUART() {
    char buf;
    int n = read(uart_fd, &buf, 1);
    return (n > 0) ? buf : -1;
}

void ServoControl::handleCommand(char command) {
    switch (command) {
        case 'w':
            if (valueDir <= 170) {
                valueDir += 10;
                digitalPotWriteDir(valueDir);
                std::cout << "Dir increased to " << valueDir << std::endl;
            }
            break;

        case 's':
            if (valueDir >= 10) {
                valueDir -= 10;
                digitalPotWriteDir(valueDir);
                std::cout << "Dir decreased to " << valueDir << std::endl;
            }
            break;

        case 'o':
            if (valueSpeed <= 170) {
                valueSpeed += 10;
                digitalPotWriteSpeed(valueSpeed);
                std::cout << "Speed increased to " << valueSpeed << std::endl;
            }
            break;

        case 'l':
            if (valueSpeed >= 10) {
                valueSpeed -= 10;
                digitalPotWriteSpeed(valueSpeed);
                std::cout << "Speed decreased to " << valueSpeed << std::endl;
            }
            break;

        default:
            std::cout << "Invalid command." << std::endl;
            break;
    }
}

void ServoControl::digitalPotWriteDir(int value) {
    if (value >= 0 && value <= 180) {
        softPwmWrite(pinDir, value);
    }
}

void ServoControl::digitalPotWriteSpeed(int value) {
    if (value >= 0 && value <= 180) {
        softPwmWrite(pinSpeed, value);
    }
}

void ServoControl::run() {
    std::cout << "Raspberry Pi is ready to receive commands via UART." << std::endl;
    std::cout << "Use 'w' to increase Dir, 's' to decrease Dir." << std::endl;
    std::cout << "Use 'o' to increase Speed, 'l' to decrease Speed." << std::endl;

    while (true) {
        char command = readUART();
        if (command != -1) {
            handleCommand(command);
        }
    }
}
