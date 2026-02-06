#include <wiringPi.h>
#include <iostream>
#include "MCP4131.h"
#include "bluetooth.h"

int main()
{
    wiringPiSetup();  // Initialize wiringPi

    // Initialize two MCP4131 digipots with different CS pins
    MCP4131 digipot1(0); // GPIO 17 (WiringPi pin 0)
    MCP4131 digipot2(1); // GPIO 18 (WiringPi pin 1)

    Bluetooth bt("/dev/rfcomm0", 9600);  // Adjust this to your Bluetooth serial port

    std::cout << "Control digipot1 with 'w' (increase) and 's' (decrease)." << std::endl;
    std::cout << "Control digipot2 with 'o' (increase) and 'l' (decrease)." << std::endl;

    unsigned char value1 = 0;
    unsigned char value2 = 0;

    while (1)
    {
        int input = bt.readByte();
        if (input != -1)
        {
            switch (input)
            {
            case 'w':
                if (value1 < 127) value1++;
                std::cout << "Digipot1 increased to: " << static_cast<int>(value1) << std::endl;
                digipot1.WriteData(value1);
                break;
            case 's':
                if (value1 > 0) value1--;
                std::cout << "Digipot1 decreased to: " << static_cast<int>(value1) << std::endl;
                digipot1.WriteData(value1);
                break;
            case 'o':
                if (value2 < 127) value2++;
                std::cout << "Digipot2 increased to: " << static_cast<int>(value2) << std::endl;
                digipot2.WriteData(value2);
                break;
            case 'l':
                if (value2 > 0) value2--;
                std::cout << "Digipot2 decreased to: " << static_cast<int>(value2) << std::endl;
                digipot2.WriteData(value2);
                break;
            default:
                std::cout << "Invalid input. Use 'w' and 's' for digipot1, 'o' and 'l' for digipot2." << std::endl;
                break;
            }
        }
        delay(100);
    }

    return 0;
}



