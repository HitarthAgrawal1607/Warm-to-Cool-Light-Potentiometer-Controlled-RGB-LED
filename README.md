# Warm-to-Cool Light — Potentiometer-Controlled RGB LED

A simple Arduino project (built and simulated in Tinkercad) where turning a potentiometer smoothly shifts a light from a warm tone to a cool tone, using a single RGB LED.

## What it does

Turning the potentiometer knob reads an analog voltage on pin `A2`. That value is scaled and used to drive an RGB LED's red and blue channels in opposite directions — as red fades down, blue fades up (and vice versa) — creating a live warm-to-cool color blend controlled entirely by hand.

## Hardware used

- Arduino Uno R3
- 1x Potentiometer
- 1x RGB LED (common cathode)
- 3x resistors (one per RGB LED leg — R, G, B)
- Breadboard + jumper wires

## Wiring

| Component leg | Connects to |
|---|---|
| Potentiometer outer pins | 5V and GND |
| Potentiometer wiper (middle pin) | Arduino `A2` |
| RGB LED — common cathode | GND rail |
| RGB LED — R leg | Resistor → Arduino pin `9` |
| RGB LED — G leg | Resistor → Arduino pin `11` |
| RGB LED — B leg | Resistor → Arduino pin `10` |

## Code

```cpp
float readVal;
float redVal;
float blueVal;

void setup() {
  Serial.begin(9600);
  pinMode(A2, INPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
}

void loop() {
  readVal = analogRead(A2);
  redVal = (255. / 1023.) * readVal;
  blueVal = 255 - redVal;
  V2 =(5./1023.)*readVal;
  Serial.println(V2);
  analogWrite(9, redVal);   
  analogWrite(10, blueVal);  
  analogWrite(11, 0);       
}
```

## The debugging journey

This project didn't work on the first try, and the failed attempt is worth documenting because it's where the actual learning happened.

**First attempt — brightness only.** The original version read the potentiometer and used it to control the brightness of a single LED via `analogWrite`. It worked, but it only changed brightness, not color — a single-color LED doesn't shift toward "warm" as it dims, unlike an old incandescent bulb, which shifts color due to filament physics. LEDs just get dimmer while staying the same wavelength.

**Second attempt — two separate LEDs.** To get an actual color shift, I wired two LEDs (one amber, one blue) to two separate PWM pins, and drove them in opposite directions from the same potentiometer reading (`coolVal = 255 - warmVal`). The logic was correct and the LEDs did dim/brighten oppositely — but visually, it still didn't look like a single light shifting tone. It looked like two separate bulbs, one going up and one going down, because each LED is its own physical point of light and the eye doesn't blend two separate light sources into one perceived color the way it blends color mixed *within* a single source.

**Fix — single RGB LED.** Replacing the two separate LEDs with one RGB LED (three color channels — R, G, B — inside a single bulb) fixed this. Driving the R and B channels in opposite directions from the potentiometer produces one physical light source that visibly blends from red/warm to blue/cool as the knob turns, instead of two bulbs swapping brightness.

## What I learned

- `analogWrite` controls brightness (PWM), not color — color shift requires driving multiple channels of the same light source.
- A potentiometer's outer pins are fixed (5V/GND); only the wiper (middle pin) carries the variable signal.
- Perceived color blending only works when the colors mix *before* reaching the eye — two adjacent but separate LEDs don't optically blend the way one multi-channel LED does.

## Possible next steps

- Add a small fixed value to the green channel (e.g. `analogWrite(11, 60)`) to make the warm end look more amber than pure red.
- Build the physical circuit with real hardware instead of just simulation.

