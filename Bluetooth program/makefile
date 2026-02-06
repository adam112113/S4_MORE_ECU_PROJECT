CXX = g++
CXXFLAGS = -lwiringPi

TARGET = digipot_control
SRC = main.cpp MCP4131.cpp bluetooth.cpp
HEADERS = MCP4131.h bluetooth.h

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(SRC) $(CXXFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)
