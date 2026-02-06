#include <stdio.h>
#include <wiringPiSPI.h>
#include <stdint.h>
#include <unistd.h>
//#include <time.h>

// Define SPI channel (0 or 1)
#define SPI_CHANNEL 0

// Define MCP4261 commands
#define MCP4261_WRITE_WIPER_0 0x00
#define MCP4261_WRITE_WIPER_1 0x01
#define MCP4261_SHUTDOWN       0x02
#define MCP4261_READ_WIPER_0   0x04
#define MCP4261_READ_WIPER_1   0x05
#define MCP4261_READ_TCON      0x06
#define MCP4261_WRITE_TCON     0x07

// function for delay
//void delay(int number_of_seconds)
//{
//    int milli_seconds = 1000 * number_of_seconds;
//    clock_t start_time = clock();
    
//    while (clock() < start_time + milli_seconds)
//         ;
//}

// Function to initialize SPI
//void spiInit() {
//    fd = wiringPiSPISetup(SPI_CHANNEL, 1000000); // SPI speed 1MHz
//}



// Function to write to MCP4261
void mcp4261Write(uint8_t command, uint8_t data) {
    uint8_t buffer[2];
    buffer[0] = command;
    buffer[1] = data;
    wiringPiSPIDataRW(SPI_CHANNEL, buffer, 2);
    usleep(100); // Small delay for stability
}

// Function to set resistance value
void setResistance(float resistance) {
    if (resistance < 0) resistance = 0;
    if (resistance > 5000) resistance = 5000;
    
    // Calculate the wiper position
    uint8_t wiperPosition = (uint8_t)(resistance / 5000.0 * 256);
    
    // Write wiper positions for both channels
    mcp4261Write(MCP4261_WRITE_WIPER_0, wiperPosition);
    mcp4261Write(MCP4261_WRITE_WIPER_1, wiperPosition);
}

int main() {
    int fd;
    // Initialize SPI
    fd = wiringPiSPISetup(SPI_CHANNEL, 1000000); // SPI speed 1MHz
    //spiInit();
    printf("Initializing\n");
    printf("Init result: %d", fd);
    
    // Set maximum resistance (5k)
    setResistance(5000);
    //delay(5);
    setResistance(2500);
    //delay(5);
    setResistance(1000);
    

    return 0;
}
