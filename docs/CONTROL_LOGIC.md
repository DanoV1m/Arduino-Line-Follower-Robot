# Control logic

Five active-low sensors feed a host-testable decision function. All-white stops, all-black continues straight, symmetric ambiguous patterns without center stop. Single-sided outer detections have priority. Motor commands mirror left to right and are constrained to PWM range.

Run the host regression:
```sh
g++ -std=c++11 -Wall -Wextra -Werror tests/control_logic_test.cpp -o /tmp/robot-test
/tmp/robot-test
```

The same test also includes the unchanged Arduino sketch with mock pin I/O. It checks startup, all 32 active-low sensor patterns, left/right motor direction and PWM, and transitions from motion to lost or ambiguous readings. All-black remains a straight-through intersection policy. These assertions check commands issued by the code; they do not measure motor power, braking, or physical track behavior.

PID is implemented as an optional experimental mode. Validate wiring and motor polarity with wheels lifted and measure repeated runs before enabling new control modes. Physical behavior is not yet verified.

## Experimental PID mode
A discrete weighted-sensor PID with bounded integral, conditional anti-windup, 20 ms minimum sample period and line-loss reset is included. `USE_PID` is false by default. Gains are illustrative, not hardware-calibrated. Confirm wiring, motor polarity and sensor calibration before physical testing. The robot remains in the revised state-machine decision mode by default.
