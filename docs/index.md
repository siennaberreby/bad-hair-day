# Bad Hair Day

I have curly hair and sometimes I spend time doing it and then go outside and it changes in five minutes. I thought it would be funny to make a little character that has bad hair days too. The idea was that I could look at its hair before leaving home and get a sense of how humid it was outside.

## How it works

The ESP32 gets the current NYC humidity from Open-Meteo about once a minute. The code reads `current.relative_humidity_2m` from the response and passes the percentage to `showHumidity`. That function updates the screen and tells the motor where to turn. Under 45% it says Good Hair Day. From 45% to 74% it says Frizz Alert. At 75% and up it says Don't Even Bother.

The line that connects the weather to the movement is:

```cpp
const long pulseUs = map(humidity, 0, 100, 1150, 1850);
```

It turns the humidity percentage into a pulse length the servo can use. I kept the range limited so I could check that the hair had room to move.

## What I changed

The first sketch printed the percentage and message in Serial Monitor. The servo pin was set to `-1` until I knew which board I had. Once I identified the TTGO T-Display, the sketch used pin 27 and the TFT_eSPI setup for that screen.

```cpp
// First sketch
constexpr int SERVO_PIN = -1;
// Add the board-specific screen output here.

// Final sketch
constexpr int SERVO_PIN = 27;
TFT_eSPI screen;
```

The screen worked first but the servo stayed still. In my wiring photo one jumper went into a group of breadboard holes far away from the ESP32. That row did not connect to a board pin. I moved the jumper from the servo's yellow wire into the same row as pin 27 and the motor moved when I switched between 30% and 90%.

Wi-Fi was a separate problem. The Serial Monitor responded to the test controls but kept saying Waiting for Wi-Fi when I asked for a live reading. My Mac was on my phone hotspot and the ESP32 still had to join on its own. The first version used Wi-Fi constants in the sketch. I switched to setting the network over USB so I could update the hotspot without uploading the whole sketch again or sharing the password with the code.

```cpp
// First sketch
WiFi.begin(WIFI_NAME, WIFI_PASSWORD);

// Final sketch after reading new settings over USB
WiFi.persistent(true);
WiFi.disconnect(false, false);
WiFi.begin(name.c_str(), password.c_str());
```

Once the board joined my phone hotspot it reported a live reading of 41%. It later dropped the connection and rejoined. The test readings still worked over USB during the interruption. I used them to show both hair positions because the real weather usually stays close to the same during a short demo.

## The printed parts

I started with my Lab 4 arrow-shaped horn in Onshape. The round toothed end fits over the servo shaft. The final version kept that socket and added five rounded curls at the other end and three shallow grooves to make it look more like hair. I printed that part and the course stand. For the working setup I kept the ESP32 on the breadboard next to the stand so the screen and the wired servo could both stay connected.

## AI support

I came up with the idea, built the physical setup and tested it. I used OpenAI Codex in this project to help write and upload the Arduino code, edit the horn in Onshape, troubleshoot the wiring and Wi-Fi from photos and serial output, and draft this documentation. The demo troubleshooting screenshot shows GPT-6.2 Sol Light. I did not record the model for every earlier step.

Two prompts I used were:

- “Can we, can we write code or something for now to prepare for when the ESP arrives”
- “debug the wifi message - am i connected ot the right port”

## Demo

<!-- Add the recorded demo video here. It should show the live reading and the labeled 30% and 90% test readings. -->

[Project code and CAD files](../README.md)
