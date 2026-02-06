#include "MCP4131.h"
#include <wiringPi.h>
#include <wiringPiSPI.h>
#include <unistd.h>
#include <cstdio>

MCP4131::MCP4131(int csPin) : csPin(csPin)
{
    pinMode(csPin, OUTPUT);
    digitalWrite(csPin, HIGH);  // Deselect the chip

    if (wiringPiSPISetup(SPI_CHANNEL, SPI_SPEED) < 0) {
        perror("SPI Setup failed");
    }
}

MCP4131::~MCP4131() {}

void MCP4131::WriteData(unsigned char value)
{
    if (value > 127) value = 127; // Clamp to 7-bit max value

    unsigned char buffer[2];
    buffer[0] = 0x00;  // Command byte for writing to the wiper
    buffer[1] = value;

    digitalWrite(csPin, LOW);  // Select the chip
    wiringPiSPIDataRW(SPI_CHANNEL, buffer, 2);
    digitalWrite(csPin, HIGH); // Deselect the chip
    usleep(10);
}
