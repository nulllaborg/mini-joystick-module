# MINI-Joystick-Handle

## Product Iamge

![](./picture/joystick_handle.png)

## Introduction

The mini-joystick controller consists of a joystick (X and Y axes) and five buttons (A, B, C, D, and a central "OK" button integrated into the joystick).

The joystick controls movement based on two contact points: one for left-to-right movement and the other for up-to-down. An onboard MCU (Microcontroller Unit) reads the varying voltage levels from two potentiometers on the X and Y axes via an ADC (Analog-to-Digital Converter) to identify specific positions.

The analog values for both the X and Y axes range from 0 to 255, representing positions from left to right and top to bottom, respectively. In its neutral state (no operation), the analog value for both axes is 128.

The five buttons (A, B, C, D, and OK) each support five distinct states:

* Press

* Release

* Single-click

* Double-click

* Long press

The main controller connects to the joystick's PH2.0 interface via the I2C protocol to read the real-time operational status of the device.

## Schematic

![](./picture/joystick_handle_schematic.png)

[click here to view the schematic](./mini-joystick_schematic.pdf)

## Pinout Definition

| PIN Label | Name | Description                    |
|:---------:|:----:|:------------------------------:|
| G         | GND  | Ground (Negative Power Supply) |
| V         | VCC  | 5V Power Supply Input          |
| SDA       | SDA  | I2C Serial Data line           |
| SCL       | SCL  | I2C Serial Clock line          |

Module Parameters
-----------------

| Parameter         | Specifications          |
|:-----------------:|:-----------------------:|
| Operating Voltage | DC 5V                   |
| Communication     | I2C Protocol (SDA, SCL) |
| I2C Address       | 0x5A                    |
| Dimensions        | 90*40mm                 |

Mechanical dimensional drawings
---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

![](./picture/joystick_handle_assembly.png)

[Click here download the mini-joystick module 3D file](https://github.com/nulllaborg/mini-joystick-module/releases/download/V1.0.0/mini-joystick_3d.zip)

## Arduino Example

[Click here download the sample program](https://github.com/nulllaborg/mini-joystick-module/releases/download/V1.0.0/joystick_handle.zip)

| Mini-Joystick button name | Joystick_handle library corresponds to the name |
| ------------------------- | ----------------------------------------------- |
| A                         | BUTOON_A                                        |
| B                         | BUTTON_B                                        |
| C                         | BUTTON_C                                        |
| D                         | BUTTON_D                                        |
| Left stick press          | BUTTON_OK                                       |
| Left stick X              | AnalogRead_X                                    |
| Left stick Y              | AnalogRead_Y                                    |

```c
#include "JoystickHandle.h"

JoystickHandle myJoystickHandle(JOYSTICK_I2C_ADDR);

void setup() {
  Serial.begin(115200);                                              // set the baud rate 115200
}

void loop() {
  if (myJoystickHandle.Get_Button_Status(BUTTON_A) == PRESS_DOWN) {  // Determine if button A is pressed
    Serial.println("Button A Pressed");
  }
  if (myJoystickHandle.Get_Button_Status(BUTTON_B) == PRESS_DOWN) {  // Determine if button B is pressed
    Serial.println("Button B Pressed");
  }
  if (myJoystickHandle.Get_Button_Status(BUTTON_C) == PRESS_DOWN) {  // Determine if button C is pressed
    Serial.println("Button C Pressed");
  }
  if (myJoystickHandle.Get_Button_Status(BUTTON_D) == PRESS_DOWN) {  // Determine if button D is pressed
    Serial.println("Button D Pressed");
  }
  if (myJoystickHandle.Get_Button_Status(BUTTON_OK) == PRESS_DOWN) {  // Detect if the joystick button is pressed
    Serial.println("Button OK Pressed");
  }
  Serial.print("Value_X: ");
  Serial.println(myJoystickHandle.AnalogRead_X());  // Read and print the analog value of the joystick X-axis
  Serial.print("Value_Y: ");
  Serial.println(myJoystickHandle.AnalogRead_Y());  // Read and print the analog value of the joystick Y-axis
  // Serial.println(myJoystickHandle.Get_Button_Status(BUTTON_A));    // Read button A state
  delay(50);
}


```

**Expected Result:** The mini-joystick's power indicator turns **solid red**. Open the **Arduino IDE Serial Monitor** to view the real-time values of each button and the joystick.
