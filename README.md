#IoT Smart Safe

An IoT-enabled smart safe built with an ESP32-S3, keypad authentication, LCD feedback, a servo-controlled locking mechanism, MQTT communication, and Node-RED monitoring.

The project demonstrates how embedded systems, physical access control, and IoT communication can be integrated into a functional security prototype.

---

#Project Overview

The IoT Smart Safe allows users to unlock a physical safe by entering a four-digit password through a keypad.

The ESP32 processes the entered password, displays the result on an LCD, and controls a servo motor connected to the locking mechanism.

The safe can also receive password commands remotely through MQTT. Node-RED is used to send commands, monitor access events, and record system activity.

---

#Key Features

- Four-digit keypad authentication
- Password masking on the LCD
- Access-granted and access-denied feedback
- Servo-controlled locking mechanism
- Automatic relocking after five seconds
- Wi-Fi connectivity
- MQTT-based remote access
- Node-RED monitoring and control
- Access-event publishing
- Wokwi simulation
- Functional cardboard hardware prototype

---

##System Architecture

```text
Local Access
4×4 Keypad
     │
     ▼
ESP32-S3 ─────► 16×2 I²C LCD
     │
     ▼
Servo Locking Mechanism


Remote Access
Node-RED
     │
     ▼
MQTT Broker
     │
     ▼
ESP32-S3
     │
     ├────► Servo Lock
     └────► Access Event Response
