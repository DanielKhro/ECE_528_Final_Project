# Overview
This project goes over the idea and implementation of a mini F1 car simulated using audio, motors, and lights. The original idea was to load multiple vehicle profiles but I got ahead of myself and decided that I should commit to a fully dedicated F1 car. Over time, more vehicle profiles will be added but for the scope of what I wanted to achieve, this project has done so. Using PWM signals to operate the motors, DFPlayer Mini and more, the project was a success all through C. The audio is that of the 2004 Ferrari V10. The audio was sampled of a live on board so all sounds are raw recordings of engine acceleration, startup, idle, and deceleration. The profile was loaded to simulate brake lights and even though these cars do not have headlights, they were integrated for visual effect. The DFPlayer Mini uses precise timing for initialization while relying on our own generated packets. With all of these combined connected to a speaker, the system works and operates as an F1 car.

# System Architecture
Wireless commands are transmitted from a mobile device through Bluetooth Low Energy (BLE) using the Adafruit Bluefruit LE UART Friend module. Incoming UART data is handled through an interrupt-driven circular buffer, allowing the microcontroller to receive and process controller packets without blocking other system operations.

Validated controller packets determine the vehicle's movement while synchronizing motor operation, engine sound effects, and chassis lighting. Two cooperating finite state machines manage engine states and audio playback transitions, utilizing SysTick timing and feedback from the DFPlayer Mini's BUSY pin.

- Bluetooth Communication
- Packet Processing
- Motor Control
- Audio Control
- FSM
- Vehicle Lighting
- Timing Controls
- Serial Debugging


# Interfaces and Peripherals Used

- **eUSCI_A0 (UART)**
  - Operates at 115200 baud with an 8N1 configuration.
  - Provides serial terminal communication, debugging, and system diagnostics.

- **eUSCI_A2 (UART)**
  - Operates at 9600 baud with an 8N1 configuration.
  - Communicates with the DFPlayer Mini for audio playback, volume adjustment, looping, and playback control.

- **eUSCI_A3 (UART)**
  - Operates at 9600 baud with an 8N1 configuration.
  - Communicates with the Adafruit Bluefruit LE UART Friend.
  - Utilizes interrupt-driven reception and a 64-byte circular buffer.
  - Implements non-blocking packet parsing and checksum validation.

- **Timer_A0 (PWM)**
  - Generates PWM signals at a frequency of 50 Hz.
  - Controls the speed of the left and right DC motors through adjustable duty cycles.

- **SysTick Timer**
  - Generates periodic interrupts at 1 ms intervals.
  - Provides timing for finite state machine transitions, audio playback timeouts, and motor safety control.

- **General Purpose Input/Output (GPIO)**
  - Controls motor direction and enable signals.
  - Controls the vehicle's headlights and brake lights.
  - Monitors the active-low BUSY signal from the DFPlayer Mini.
  - Controls the Bluetooth module's command and data modes.

- **Nested Vectored Interrupt Controller (NVIC)**
  - Enables and manages Bluetooth UART receive interrupts.
  - Allows incoming Bluetooth data to be received independently of the main program loop.

- **Bluetooth Low Energy (BLE)**
  - Establishes wireless communication between the mobile application and the vehicle.
  - Transmits directional button press and release packets.

- Register-level UART communication.
- Interrupt-driven data reception.
- 8-bit one's complement checksum validation for Bluetooth packets.
- 16-bit two's complement checksum generation for DFPlayer commands.
- Hardware-based PWM motor control.
- GPIO-based audio playback feedback.

# Verification and Testing
The system was validated through successive subsystem tests and a final full-system integration. Results confirmed successful Bluetooth communication, PWM-based motor control, audio playback, finite state machine transitions, and automatic vehicle lighting. Further testing verified checksum calculations, interrupt-driven data reception, playback feedback, and motor safety timeouts. All final integration and stability tests passed, demonstrating effective synchronization of vehicle movement, engine sounds, and lighting.

https://youtu.be/QM2JBwqdDL8?is=9yHnF-boOW88y1t8
Clip of the vehicle with an automated startup and idle controlled by the FSM. Brake lights and headlights appear after the startup.

Movement clip could not be uploaded, I had no other camera but was able to live demo.
# Conclusion
The F1 themed robot successfully integrates bluetooth communication, PWM motor control, engine sound effects and different states, and vehicle lighting using the MSP432P401R MCU. The project carries out register level programming that are interrupt driven with a stable system design that is all interconnected with the FSM. Future improvments could include speed dependent sounds, an enclosure for the vehicle, and gradual acceleration.

# References
[1] Texas Instruments, MSP432P4xx SimpleLink Microcontrollers Technical Reference Manual, SLAU356I, rev. Jun. 2019.

[2] Texas Instruments, TI Robotics System Learning Kit MAX (TI-RSLK MAX) User Guide, SEKP166.

[3] Texas Instruments, TI-RSLK MAX Module 13: Periodic Interrupts Using Timers.

[4] Adafruit Industries, “Adafruit Bluefruit LE UART Friend — Bluetooth Low Energy,” Product ID 2479.

[5] Adafruit Industries, “Bluefruit LE Connect for iOS and Android — Controller,” Adafruit Learning System.

[6] DFRobot, “DFPlayer Mini MP3 Player,” SKU DFR0299, DFRobot Wiki.

[7] DFRobot, “DFRobotDFPlayerMini,” GitHub source code repository.

[8] A. Nanas, ECE 528/L Robotics and Embedded Systems, Fall 2026, course-provided instructional materials.