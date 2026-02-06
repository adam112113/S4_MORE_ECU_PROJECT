CXX = g++
CXXFLAGS = -lwiringPi
TARGET = servo_control
SRC = main.cpp servo_control.cpp
HEADERS = servo_control.h

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) -o $(TARGET) $(SRC) $(CXXFLAGS)

clean:
	rm -f $(TARGET)
