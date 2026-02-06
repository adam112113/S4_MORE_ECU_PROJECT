#include "servo_control.h"

int main() {
    ServoControl servoControl(0, 1); // WiringPi pin numbers
    servoControl.initialize();
    servoControl.run();
    return 0;
}
