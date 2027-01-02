# ESP32 Wi-Fi Smart Lock

A smart lock prototype built on an ESP32. You lock and unlock it from your
phone over the local network, and a servo moves the lock.

**Status:** Working prototype, in active development.

## What works now

- Lock and unlock from a web page served by the ESP32
- Servo control, with the onboard LED showing the state (on = unlocked)
- Starts locked after every power-up or reset
- Reconnects to Wi-Fi if the connection drops
- Blinks a warning after a brownout (low voltage) reset

## Roadmap

- [x] Wi-Fi connection and web page
- [x] Servo control
- [x] Lock logic in its own class
- [ ] PIN with a limit on wrong attempts
- [ ] LCD screen showing the lock status
- [ ] Keypad for entering the PIN at the door
- [ ] Distance sensor that wakes the screen when someone approaches
- [ ] Event log
- [ ] Sliding bolt on a small model door

## Hardware

- Freenove ESP32-WROVER-E
- SG90-type servo
- 5V USB wall adapter

| Servo wire | ESP32 |
|---|---|
| Power (red) | 5V |
| Ground (brown or black) | GND |
| Signal (orange or yellow) | GPIO 13 |

Use a wall adapter. My computer's USB port could not supply the servo's
current spikes, which caused disconnects and resets.

## Project structure

```
include/secrets.example.h   Template for the Wi-Fi settings
lib/LockCore/               Lock state and rules, no hardware code
src/main.cpp                Wi-Fi, web page, servo and LED
```

## Design notes

- **Logic is separate from hardware.** `LockCore` knows nothing about the
  servo or Wi-Fi, so the web page and the keypad can share the same rules.
- **The servo is released after each move.** It saves power and stops the
  buzzing. In a real lock, the bolt should carry the load, not the motor.
- **The signal stops before the servo is detached.** Detaching right away
  sometimes made the servo drift, most likely by cutting a pulse short.

## Setup

1. Install [PlatformIO](https://platformio.org/).
2. Copy `include/secrets.example.h` to `include/secrets.h` and enter your
   Wi-Fi name and password. Git ignores this file. The ESP32 only supports
   2.4 GHz networks.
3. Set `upload_port` and `monitor_port` in `platformio.ini` for your computer.
4. Build and upload, then open the IP address shown in the Serial Monitor.

## Security

This is a prototype, so don't use it as the only lock on a real door. There
is no PIN yet, so anyone on the same network can unlock it, and the page uses
plain HTTP.

## Built with

C++ (Arduino framework), PlatformIO, HTML and CSS