# NULLLAB Mini Joystick

Read a two-axis thumbstick, its push switch and four **A / B / X / Y** buttons over I²C. The module measures the stick position and detects button events onboard. Your controller needs only two signal pins, plus power and ground.

<p align="center">
  <img src="images/mini-joystick.webp" width="520" alt="Mini Joystick front view with the thumbstick on the left, the I²C connector at the top and four colored buttons on the right">
</p>

With the connector at the top, **Y** is yellow (top), **B** is white (right), **A** is red (bottom) and **X** is blue (left). Press the thumbstick straight down to use the fifth button.

This guide walks you through a first input test. Download and extract the project ZIP, then follow the instructions for your board.

## 1. Connect the module

Disconnect power before wiring. Match the labels on the board, even if your cable colors differ. Viewed from the front as shown above, the labels under the PH2.0 connector read **SCL, SDA, V, G** from left to right.

| Module | Arduino Uno R3 / classic Nano (5 V) | ESP32 | Raspberry Pi with 40-pin header |
|---|---|---|---|
| G / GND | GND | GND | GND · pin 6 |
| V / VCC | 5 V | 3.3 V | 3.3 V · pin 1 |
| SCL · clock | A5 | SCL (e.g. GPIO22) | GPIO3 · pin 5 |
| SDA · data | A4 | SDA (e.g. GPIO21) | GPIO2 · pin 3 |

Use 3.3 V for the ESP32 and Raspberry Pi connections. Keep 5 V off their GPIO pins. The Pi pin numbers above refer to physical header positions.

**ESP32 pin selection.** Use the default SDA and SCL pins shown in your board’s pinout. GPIO21 (SDA) and GPIO22 (SCL) are common on the original ESP32. Other boards, including ESP32-C3 and ESP32-S3 models, may use different pins. The sketch uses the defaults for the board you select in Arduino IDE.

## 2. Run one example

### Arduino Uno, Nano or ESP32

Use Arduino IDE on Windows, macOS or Linux. You can complete the test entirely in the IDE.

1. Open [QuickCheck.ino](examples/QuickCheck/QuickCheck.ino) in Arduino IDE. The sketch uses the built-in Wire library.
2. Connect the board with a USB data cable. In **Boards Manager**, install **Arduino AVR Boards** for Uno R3 or classic Nano, or **esp32 by Espressif Systems** for ESP32.
3. Select the board that matches your hardware and its port under **Tools**. If you’re unsure which port to choose, unplug the board and reconnect it. Select the port that reappears.
4. Save a copy of your existing project before uploading. **Upload** replaces the program on the board.
5. Click **Upload**, then open **Tools → Serial Monitor** and select **115200 baud**. Continue to **Check the controls**.

**Optional ESP32 wiring.** If you wired SDA to GPIO21 and SCL to GPIO22 and these differ from your board defaults, replace `Wire.begin();` with `Wire.begin(21, 22);` before uploading. Use only pins available on your board. The first number is SDA and the second is SCL.

### Raspberry Pi running Raspberry Pi OS

These steps use the Linux I²C interface on a Raspberry Pi computer. A Pico requires different software.

1. Run `sudo raspi-config`, select **Interface Options → I2C** and enable it. Reboot if prompted.
2. On the Raspberry Pi, open a terminal in the extracted folder containing this README. Install the I²C package and start the [Python example](examples/quick_check.py).

```bash
sudo apt update
sudo apt install -y python3-smbus
/usr/bin/python3 examples/quick_check.py
```

Press **Ctrl+C** to stop the monitor when you finish testing.

## 3. Check the controls

The monitor prints all five button values once at startup, then reports changes. Stick readings refresh four times per second. A typical sequence looks like this:

```text
X=128 Y=128
X=210 Y=127
Button 0x21 = 0
Button 0x21 = 1
Button 0x21 = 3
Button 0x21 = 8
```

Here, the stick moved to the right. The red A button at register `0x21` was pressed, released and recognized as a single click, then returned to idle. A brief event may fall between samples.

| Try this | What to look for |
|---|---|
| Release the stick | X and Y settle near 128. A small offset is normal. |
| Move left, then right | X decreases, then increases. |
| Move up, then down | Y rises toward 255, then falls toward 0. |
| Press straight down on the stick | The center switch reports a button event. |
| Tap A, B, X and Y one at a time | Each button changes a different register. |

### Test single clicks, double clicks and long presses

Watch the lines beginning with `Button 0x21` for the red **A** button. Pause for a second between tests. The module identifies each gesture and reports an event code over I²C.

| Try this | Event codes in order | What to look for |
|---|---|---|
| Tap A once and wait | `0 → 1 → 3 → 8` | **3** confirms a single click. |
| Tap A twice in quick succession | `0 → 1 → 0 → 1 → 4 → 8` | **4** confirms a double click. If you see two single clicks, tap faster. |
| Hold A for two seconds, then release | `0 → 5 → 6 → 1 → 8` | **5** marks the start of a long press, followed by **6** while held. |

In this test, click events appeared about **0.3 seconds after the last release**. The long press started about **1 second after pressing A**. These are observed timings. Brief events such as **5** can fall between reads, so keep polling even when the stick is still.

If a single click and a double click trigger different actions, wait for **3** or **4**. Acting on the first press (**0**) would also trigger the single-click action during a double click.

The X and Y **buttons** are separate from the X and Y **axes**. Use the register table below to match each button to its output.

## I²C reference

The table below applies to the ABXY module shown above. The default **7-bit device address** is `0x5A`. Each read selects a register and requests one byte.

| Register | Input | Returned value |
|---|---|---|
| `0x10` | Horizontal position | 0–255, left to right |
| `0x11` | Vertical position | 0–255, bottom to top |
| `0x20` | Stick push switch | Event code |
| `0x21` | A · red · bottom | Event code |
| `0x22` | Y · yellow · top | Event code |
| `0x23` | B · white · right | Event code |
| `0x24` | X · blue · left | Event code |

| Code | Meaning | Code | Meaning |
|---|---|---|---|
| 0 | Pressed | 4 | Double click |
| 1 | Released | 5 | Long press started |
| 2 | Repeat | 6 | Long press held |
| 3 | Single click | 8 | Idle |

The A button returned all listed codes except **2**. The earlier firmware guide lists **2** for repeat, but this event remains unverified on the ABXY revision.

A value of **0** means a press. Check for it explicitly. For example, inside the Arduino sketch's button-change block, use `if (regs[i] == 0x20 && values[i] == 0)` to detect a press of the stick switch.

## Troubleshooting

| Symptom | What to check |
|---|---|
| No output or unreadable text | Select the correct USB port and 115200 baud. Close other serial monitors and press Reset. |
| Read failed at 0x5A | Power off and check GND and supply voltage. Verify that SDA and SCL match the board selected in Arduino IDE or the Raspberry Pi header table. If the address was changed, update `address` in the sketch or `ADDRESS` in Python. |
| Cannot open /dev/i2c-1 | Enable I²C, reboot and run `ls -l /dev/i2c-1`. For a permission error, check that your account belongs to the i2c group. |
| Idle button prints only once | This is expected. Tap the button while watching for new lines. |
| Axes work but the button labels seem wrong | Check each register against the printed key on your module before assigning actions. |

For support, email [support@null-lab.com](mailto:support@null-lab.com) with your board model, a wiring photo and a few lines of monitor output.
