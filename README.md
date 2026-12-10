# Bad Hair Day

Bad Hair Day is a little character that reacts to NYC humidity. The higher the humidity, the more its hair sticks up. The screen shows the percentage and a message like Frizz Alert.

[Design blog post on Notion](https://app.notion.com/p/432140829f6881daa567e151ee6e6df2?pvs=204)

![The printed curl moves as the servo turns](docs/media/demo.gif)

## What you need

- Original TTGO T-Display ESP32 and a USB data cable
- Three-wire 9g micro servo, breadboard and jumper wires
- The [curly horn](cad/curly-horn.stl) and [course stand](cad/module-4-stand.stl)

## Build it

1. Print both STL files at 100% scale. Lay the horn flat with its toothed socket up. Let it cool and check that it fits over the servo shaft.
2. Unplug USB before wiring. Connect the servo signal wire (yellow or orange) to GPIO 27 and brown to GND. For the demo I connected the red wire to the board's 5V pin with USB attached. If the board resets when the servo moves, use a separate regulated 5V supply for the servo and connect its ground to ESP32 GND.
3. Open [BadHairDay.ino](BadHairDay/BadHairDay.ino) in Arduino IDE. Use the Espressif ESP32 Arduino core 3.x and install TFT_eSPI. In TFT_eSPI's User_Setup_Select.h, comment out the default setup and enable User_Setups/Setup25_TTGO_T_Display.h. Select ESP32 Dev Module and the board's USB serial port, then upload.
4. Open Serial Monitor at 115200 baud. Send `1` for 30% and `2` for 90%. Test the servo before attaching the horn. Set it to 30%, unplug the board and fit the horn in its low position. Check that the horn can swing freely.
5. For live weather, close Serial Monitor and run [connect-wifi.command](connect-wifi.command) on a Mac with Python 3. Enter a 2.4 GHz Wi-Fi network name and password. On my iPhone I used Personal Hotspot with Maximize Compatibility. The board saves the settings for next time. Reopen Serial Monitor and send lowercase `l` to return to live mode after testing.

The ESP32 fetches relative humidity from [Open-Meteo](https://open-meteo.com/en/docs). The classroom sketch uses HTTPS with certificate verification disabled.

[Editable horn model in Onshape](https://cad.onshape.com/documents/0b0280f8b1ad774d8608ba9f/w/aa292430d45c3ac488ecdb3e/e/703dcaae8640159470c9089d)
