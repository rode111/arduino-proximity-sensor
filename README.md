# Arduino Proximity Radar

An Arduino Uno project that measures distance with an ultrasonic
sensor and warns with LEDs and a buzzer. The closer an object gets,
the faster the buzzer beeps.


## Parts used
- Arduino Uno
- HC-SR04 ultrasonic sensor
- Piezo buzzer
- Red LED and green LED, each with a resistor
- Breadboard and jumper wires

## Wiring
| Component          | Arduino pin |
|--------------------|-------------|
| HC-SR04 VCC        | 5V          |
| HC-SR04 GND        | GND         |
| HC-SR04 Trig       | D9          |
| HC-SR04 Echo       | D10         |
| Buzzer (+)         | D6          |
| Red LED (+)        | D4          |
| Green LED (+)      | D7          |
| Buzzer and LED (-) | GND         |

Each LED has a series resistor ([value] ohms) to limit current.

## How it works
1. The Arduino sends a 10 microsecond pulse to the sensor's Trig pin.
2. The sensor emits an ultrasonic burst. The Echo pin stays HIGH
   until the sound bounces back, and `pulseIn()` measures that time.
3. Distance is calculated from the speed of sound:
   `distance = duration * 0.034 / 2` (centimeters, divided by 2
   because the sound travels there and back).
4. If an object is closer than 15 cm, the red LED turns on, the
   green LED turns off, and the buzzer beeps. The pause between
   beeps shrinks from 600 ms at 15 cm to 80 ms at 3 cm.
5. If nothing is in range (or the echo times out after 30 ms),
   the green LED stays on and the buzzer is silent.
6. Distance readings are also printed over Serial at 9600 baud.

## What I learned
- How ultrasonic distance sensing works
- Using `map()` and `constrain()` to turn a distance into a beep rate
- Using a timeout in `pulseIn()` so the program doesn't hang
- Tuning the behavior: the first version triggered at the wrong
  distance and the buzzer was too loud and annoying. I adjusted the
  detection range to 15 cm and changed the beep length and the pause
  between beeps (40 ms beep, 80-600 ms gap based on distance) until
  it felt right.
- Code values need tuning against the physical setup, so testing
  with real hardware matters.

## Next steps
- Add a servo to sweep the sensor and map the area
- Send readings wirelessly with an ESP32 over an encrypted connection
