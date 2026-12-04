// Host-only digital I/O fixture. The production sketch is included unchanged.
#pragma once
#include <array>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <iostream>

namespace sketch_io {
constexpr int low = 0, high = 1, input = 0, output = 1;
constexpr int leftEnable = 5, leftForward = 7, leftReverse = 6;
constexpr int rightEnable = 10, rightForward = 9, rightReverse = 8;
constexpr std::array<int, 5> sensors{{14, 15, 16, 17, 18}};

struct Board {
  std::array<int, 20> mode, inputLevel, outputs, pwm;
  unsigned long now = 0;
  unsigned long baud = 0;
  Board() {
    mode.fill(-1);
    inputLevel.fill(high);
    outputs.fill(-1);
    pwm.fill(-1);
  }
};

inline void require(bool condition, const std::string& explanation) {
  if (!condition) throw std::runtime_error(explanation);
}

Board board;
}

// The Uno core normally supplies these declarations and the generated sketch
// prototypes. Keep the shim at the host test boundary, not in firmware.
constexpr int LOW = sketch_io::low, HIGH = sketch_io::high;
constexpr int INPUT = sketch_io::input, OUTPUT = sketch_io::output;
constexpr int A0 = 14, A1 = 15, A2 = 16, A3 = 17, A4 = 18;
using std::abs;
inline unsigned long millis() { return sketch_io::board.now; }
inline int constrain(int x, int low, int high) {
  return x < low ? low : (x > high ? high : x);
}
inline void pinMode(int pin, int mode) { sketch_io::board.mode.at(pin) = mode; }
inline int digitalRead(int pin) {
  sketch_io::require(sketch_io::board.mode.at(pin) == INPUT, "read before sensor setup");
  return sketch_io::board.inputLevel.at(pin);
}
inline void digitalWrite(int pin, int value) {
  sketch_io::require(sketch_io::board.mode.at(pin) == OUTPUT, "write before motor setup");
  sketch_io::require(value == LOW || value == HIGH, "invalid output level");
  sketch_io::board.outputs.at(pin) = value;
}
inline void analogWrite(int pin, int value) {
  sketch_io::require(pin == sketch_io::leftEnable || pin == sketch_io::rightEnable,
                     "PWM reached an unexpected pin");
  sketch_io::require(sketch_io::board.mode.at(pin) == OUTPUT, "PWM before motor setup");
  sketch_io::require(value >= 0 && value <= 255, "PWM outside the 8-bit range");
  sketch_io::board.pwm.at(pin) = value;
}
struct SerialFixture {
  void begin(unsigned long baud) { sketch_io::board.baud = baud; }
  template<typename T> void print(const T&) {}
  template<typename T> void println(const T&) {}
};
SerialFixture Serial;

void moveRobot(int, int);
void controlMotor(int, int, int, int);
void stopRobot();
void printSensorStatus(bool, bool, bool, bool, bool);
#include "../src/robot_main_5_sensors.ino"

namespace sketch_io {
enum Behavior { Stop, Straight, SoftLeft, SoftRight, PivotLeft, PivotRight };
constexpr std::array<DriveCommand, 6> expectedDrive{{
    {0,0}, {100,100}, {80,140}, {140,80}, {-120,140}, {140,-120}
}};
// Expected baseline behavior for each black-sensor mask, from 00000 to 11111.
// Bits are ordered from far left (most significant) to far right.
constexpr std::array<Behavior, 32> expectedMasks{{
  Stop, PivotRight, SoftRight, PivotRight, Straight, PivotRight, SoftRight, PivotRight,
  SoftLeft, PivotRight, Stop, PivotRight, SoftLeft, PivotRight, Straight, PivotRight,
  PivotLeft, Stop, PivotLeft, SoftRight, PivotLeft, Straight, PivotLeft, SoftRight,
  PivotLeft, SoftLeft, PivotLeft, Stop, PivotLeft, SoftLeft, PivotLeft, Straight
}};

inline void verifyMotor(int enable, int forward, int reverse, int speed, const std::string& context) {
  require(board.pwm.at(enable) == abs(speed), context + ": unexpected PWM magnitude");
  require(board.outputs.at(forward) == (speed > 0 ? HIGH : LOW), context + ": forward bit");
  require(board.outputs.at(reverse) == (speed < 0 ? HIGH : LOW), context + ": reverse bit");
}

inline void verifyDrive(DriveCommand command, const std::string& label) {
  verifyMotor(leftEnable, leftForward, leftReverse, command.left, label + " / left");
  verifyMotor(rightEnable, rightForward, rightReverse, command.right, label + " / right");
}

inline void applyMask(unsigned mask, const std::string& context) {
  for (std::size_t i=0; i<sensors.size(); ++i) {
    const bool seesBlack = (mask & (1u << (sensors.size()-1-i))) != 0;
    board.inputLevel.at(sensors[i]) = seesBlack ? LOW : HIGH;
  }
  board.now += 1;
  loop();
  verifyDrive(expectedDrive[expectedMasks[mask]], context + " (" + std::to_string(mask) + ")");
}

inline void verifyRealSketch() {
  static_assert(!USE_PID, "This suite covers the default state-machine mode only.");
  board = Board{};
  setup();
  for (const int pin : sensors) require(board.mode.at(pin) == INPUT, "wrong sensor pin mode");
  require(board.baud == 9600, "unexpected serial setup");
  verifyDrive({0,0}, "power-up stop");

  for (unsigned mask=0; mask<expectedMasks.size(); ++mask) applyMask(mask, "sensor mask");

  applyMask(4, "tracking before losing the line");
  applyMask(0, "loss clears both motor commands");
  applyMask(16, "left pivot on reacquisition");
  applyMask(17, "ambiguous outer pair clears a pivot");
  applyMask(1, "right pivot on reacquisition");
  applyMask(10, "ambiguous inner pair clears a pivot");
  applyMask(31, "all black follows the intersection policy");

  moveRobot(-300,300);
  verifyDrive({-255,255}, "driver clamps both signed commands");
  stopRobot();
  verifyDrive({0,0}, "stop clears direction and PWM after reversal");
  std::cout << "PASS: actual sketch setup, 32 active-low masks, loss/recovery, both motors and PWM limits\n";
}
}
