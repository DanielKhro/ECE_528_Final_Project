# Overview
This project goes over the idea and implementation of a mini F1 car simulated using audio, motors, and lights. The original idea was to load multiple vehicle profiles but I got ahead of myself and decided that I should commit to a fully dedicated F1 car. Over time, more vehicle profiles will be added but for the scope of what I wanted to achieve, this project has done so. Using PWM signals to operate the motors, DFPlayer Mini and more, the project was a success all through C. The audio is that of the 2004 Ferrari V10. The audio was sampled of a live on board so all sounds are raw recordings of engine acceleration, startup, idle, and deceleration. The profile was loaded to simulate brake lights and even though these cars do not have headlights, they were integrated for visual effect. The DFPlayer Mini uses precise timing for initialization while relying on our own generated packets. With all of these combined connected to a speaker, the system works and operates as an F1 car.

# Components Used
- MSP432P401R LaunchPad
- TI-RSLK MAX Chassis
- DC Gear Motors
- Adafruit BLE UART
- DFPlayer Mini MP3 Module
- 3W 8Ohm Speaker
- PNY ELite 32GB MicroSD Card

# Software Used
- Code Composer Studio (CCS)
- Embedded C
- Adafruit Bluefruit Connect
- Better Audio Editor

# Known Issues or Limitations
There is a random bug that occurred only once but not again. The issue occurred when reversing, the entire system shut off or stopped responding, the power lights were on and chassis light was as well. The motors refused to respond, but after a restart and reprogramming, testing continued and it presented no issue.

# References
[1] Texas Instruments, MSP432P4xx SimpleLink Microcontrollers Technical Reference Manual, SLAU356I, rev. Jun. 2019.

[2] Texas Instruments, TI Robotics System Learning Kit MAX (TI-RSLK MAX) User Guide, SEKP166.

[3] Texas Instruments, TI-RSLK MAX Module 13: Periodic Interrupts Using Timers.

[4] Adafruit Industries, “Adafruit Bluefruit LE UART Friend — Bluetooth Low Energy,” Product ID 2479.

[5] Adafruit Industries, “Bluefruit LE Connect for iOS and Android — Controller,” Adafruit Learning System.

[6] DFRobot, “DFPlayer Mini MP3 Player,” SKU DFR0299, DFRobot Wiki.

[7] DFRobot, “DFRobotDFPlayerMini,” GitHub source code repository.

[8] A. Nanas, ECE 528/L Robotics and Embedded Systems, Fall 2026, course-provided instructional materials.