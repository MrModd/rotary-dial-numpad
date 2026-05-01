# rotary-dial-numpad
ESP32-S3-Zero sketch to transform old telephone's rotary dial tones to an USB keypad

## Arduino IDE configuration

- Board: Waveshare ESP32-S3-Zero
- USB CDC on boot: Enabled
- Upload mode: USB-OTG CDC (TinyUSB)
- USB mode: USB-OTG (TinyUSB)

## Wiring

The sketch uses the pin defined as `DIAL_PIN` to read the rotary dial tones.
Connect the telephone's dial output to this pin, and make sure to connect the ground
of the telephone to the ground of the ESP32-S3-Zero.
