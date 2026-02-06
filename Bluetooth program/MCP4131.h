#ifndef MCP4131_H
#define MCP4131_H

class MCP4131
{
public:
    MCP4131(int csPin);
    ~MCP4131();
    void WriteData(unsigned char value);

private:
    const int csPin;
    static const int SPI_CHANNEL = 0;
    static const int SPI_SPEED = 1000000;
};

#endif // MCP4131_H

