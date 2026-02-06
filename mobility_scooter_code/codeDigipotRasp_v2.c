#include <stdio.h>
#include <wiringPiSPI.h>
#include <wiringPi.h>
#include <stdint.h>
#include <unistd.h>

// Define SPI channels for each MCP4131
#define SPI_CHANNEL_1 0
#define SPI_CHANNEL_2 1

// Define MCP4131 commands

#define MCP4131_WRITE_WIPER 0x00
#define MCP4131_READ_WIPER  0x0C

// Function to initialize SPI
void spiInit() {
    if (wiringPiSPISetup(SPI_CHANNEL_1, 1000000) < 0) { // SPI speed 1MHz
        perror("SPI Setup failed for channel 1");
    }
    if (wiringPiSPISetup(SPI_CHANNEL_2, 1000000) < 0) { // SPI speed 1MHz
        perror("SPI Setup failed for channel 2");
    }
}

// Function to write to MCP4131
void mcp4131Write(uint8_t channel, uint8_t command, uint8_t data) {
    uint8_t buffer[2];
    buffer[0] = command;
    buffer[1] = data;
    if (wiringPiSPIDataRW(channel, buffer, 2) == -1) {
        perror("SPI Write failed");
    }
    usleep(100); // Small delay for stability
}

// Function to read from MCP4131
uint8_t mcp4131Read(uint8_t channel, uint8_t command) {
    uint8_t buffer[2];
    buffer[0] = command;
    buffer[1] = 0x00;
    if (wiringPiSPIDataRW(channel, buffer, 2) == -1) {
        perror("SPI Read failed");
    }
    return buffer[1];
}

// Function to set resistance value for a specific channel
void setWiperPosition(uint8_t channel, uint8_t position) {
    // Write wiper position
    mcp4131Write(channel, MCP4131_WRITE_WIPER, position);
    // Verify by reading back the wiper position
    uint8_t readValue = mcp4131Read(channel, MCP4131_READ_WIPER);
    if (readValue != position) {
        printf("Error: Wiper position mismatch on channel %d. Written: %d, Read: %d\n", channel, position, readValue);
    } else {
        printf("Wiper position on channel %d successfully set to %d\n", channel, position);
    }
}

int main() {
    // Initialize SPI
    spiInit();
    
    // Set wiper position for both digipots (0 to 255)
    setWiperPosition(SPI_CHANNEL_1, 50); // Example position for digipot 1
    setWiperPosition(SPI_CHANNEL_2, 70);  // Example position for digipot 2

    return 0;
}

/*
MCP4131-1           Raspberry Pi
--------------------------------
Pin 1 (CS)  -------> GPIO8 (Pin 24, CE0)
Pin 2 (SCK) -------> GPIO11 (Pin 23, SCLK)
Pin 3 (SDI/SDO) ---> GPIO10 (Pin 19, MOSI) & GPIO9 (Pin 21, MISO)
Pin 4 (Vss) -------> GND (Pin 6 or any other GND)
Pin 5 (PA)  -------> Connect to your circuit as needed
Pin 6 (PW)  -------> Connect to your circuit as needed (wiper)
Pin 7 (PB)  -------> Connect to your circuit as needed
Pin 8 (Vdd) -------> 5V (Pin 2 or Pin 4)

MCP4131-2           Raspberry Pi
--------------------------------
Pin 1 (CS)  -------> GPIO7 (Pin 26, CE1)
Pin 2 (SCK) -------> GPIO11 (Pin 23, SCLK)
Pin 3 (SDI/SDO) ---> GPIO10 (Pin 19, MOSI) & GPIO9 (Pin 21, MISO)
Pin 4 (Vss) -------> GND (Pin 6 or any other GND)
Pin 5 (PA)  -------> Connect to your circuit as needed
Pin 6 (PW)  -------> Connect to your circuit as needed (wiper)
Pin 7 (PB)  -------> Connect to your circuit as needed
Pin 8 (Vdd) -------> 5V (Pin 2 or Pin 4)
*/
