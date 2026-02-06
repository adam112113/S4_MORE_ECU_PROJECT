#include <wiringPi.h>
#include <wiringPiSPI.h>
#include <unistd.h>
#include <cstdio>

#define SPI_CHANNEL 0  // Using CE0
#define SPI_SPEED 1000000  // 1 MHz

class MCP4131
{
public:
    MCP4131()
    {
        if (wiringPiSPISetup(SPI_CHANNEL, SPI_SPEED) < 0) {
            perror("SPI Setup failed");
        }
    }

    ~MCP4131() {}

    // 7-bit values 0-127
    void WriteData(unsigned char value)
    {
        if (value > 127) value = 127; // Clamp to 7-bit max value

        unsigned char buffer[2];
        buffer[0] = 0x00;  // Command byte for writing to the wiper
        buffer[1] = value;

        wiringPiSPIDataRW(SPI_CHANNEL, buffer, 2);
        usleep(10);
    }
};

int main()
{
    wiringPiSetup();  // Initialize wiringPi

    MCP4131 digipot;

    while (1)
    {
        for (int i = 0; i < 128; i++)
        {
            digipot.WriteData((unsigned char)i);
            delay(10);
        }

        for (int i = 127; i >= 0; i--)
        {
            digipot.WriteData((unsigned char)i);
            delay(10);
        }
    }

    return 0;
}
