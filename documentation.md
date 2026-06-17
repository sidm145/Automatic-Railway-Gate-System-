# Automatic Train Level Crossing System

## 1. Components and Connections

| Component | Pin / Wire | Connection Target |
| :--- | :--- | :--- |
| **Power Source** | 2x 18650 Battery Pack | LM2596 `IN+` and `IN-` |
| **LM2596 Buck Converter** | `OUT+` (Must be tuned to **6.0V**) | Arduino `VIN`, Servo 1 `VCC`, Servo 2 `VCC` |
| | `OUT-` (GND) | **Common Ground** (Connected to all GNDs) |
| **Arduino Nano** | `5V` | HC-SR04 `VCC` |
| | `GND` | Common Ground |
| **Ultrasonic Sensor** | `VCC` | Arduino `5V` |
| (HC-SR04) | `Trig` | Arduino `D5` |
| | `Echo` | Arduino `D6` |
| | `GND` | Common Ground |
| **Servo 1 (Gate 1)** | `Signal` (Yellow/White) | Arduino `D3` |
| | `VCC` (Red) | LM2596 `OUT+` (6.0V) |
| | `GND` (Brown/Black) | Common Ground |
| **Servo 2 (Gate 2)** | `Signal` (Yellow/White) | Arduino `D10` |
| | `VCC` (Red) | LM2596 `OUT+` (6.0V) |
| | `GND` (Brown/Black) | Common Ground |
| **Active Buzzer** | `Positive (+)` | Arduino `D11` |
| | `Negative (-)` | Common Ground |
| **LED Warning Light** | `Anode` (Long Leg) | Connect via **220Ω Resistor** to Arduino `D12` |
| | `Cathode` (Short Leg) | Common Ground |

## 2. System Workflow

1. **System Idle (Clear Track):**
   * The Ultrasonic Sensor continuously sends out sound pulses to measure distance.
   * Because the distance is greater than the 15cm threshold, the Arduino keeps both Servos at the `OpenAngle` (90 degrees, pointing up).
   * The Warning LED is off, and the Buzzer is silent.

2. **Train Approaches (Detection):**
   * The train enters the sensor's line of sight. The sensor detects an object at a distance *less* than 15cm.
   * The Arduino instantly registers a "Train Detected" state.

3. **Alerts & Gate Closure:**
   * The Arduino triggers the warning alerts. The LED begins to flash and the Buzzer begins to beep synchronously every half-second (500ms).
   * Simultaneously, the Arduino signals both Servos to rotate to their closed positions (pointing horizontally to block the road).

4. **Train Passing (Gap Handling):**
   * As the train cars pass by, the gap between carriages might briefly cause the sensor to read a distance greater than 15cm.
   * To prevent the gates from jumping open between train cars, the system has a **3-second safety timer** (`clearDelay`). The timer resets every time the sensor sees any part of the train.

5. **Train Clears & Reset:**
   * The last carriage of the train passes.
   * The sensor reads a clear distance (>15cm) for a full, continuous 3 seconds.
   * The Arduino officially registers the track as clear. It turns off the LED, stops the Buzzer, and commands the Servos to rotate back to the vertical (Open) position, allowing cars to cross again.
