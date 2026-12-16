/**
 * @file main.c
 *
 * @brief Main source code for the BLE_UART program.
 *
 * This file contains the main entry point for the BLE_UART program,
 * which is used to demonstrate the BLE_UART driver.
 *
 * It interfaces with the Adafruit Bluefruit LE UART Friend Bluetooth Low Energy (BLE) module, which uses the UART communication protocol.
 *  - Product Link: https://www.adafruit.com/product/2479
 *
 * @note For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author Daniel Khrlobian
 *
 */

#include <stdint.h>
#include <stdio.h>
#include "msp.h"

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/DFPlayer.h"
#include "inc/Vehicle_Sound.h"
#include "inc/SysTick_Interrupt.h"
#include "inc/BLE_UART.h"
#include "inc/Motor.h"

#define DRIVE_PWM 8000

#define BUTTON_UP     '5'
#define BUTTON_DOWN   '6'
#define BUTTON_LEFT   '7'
#define BUTTON_RIGHT  '8'
#define DRIVE_TIMEOUT_MS 2000

static uint8_t active_button = 0;
static uint8_t motor_running = 0;
static volatile uint32_t control_ms = 0;
static uint32_t drive_start_ms = 0;

void SysTick_Handler(void)
{
    Vehicle_Sound_Tick();
    control_ms++;
}

void Stop_Vehicle(void)
{
    Motor_Stop();

    if (motor_running)
    {
        motor_running = 0;

        Vehicle_Sound_SetState(ENGINE_DECELERATION);
    }
}

void Decode_Controller_Packet(char BLE_UART_Buffer[])
{
    uint8_t button = BLE_UART_Buffer[2];
    uint8_t pressed = BLE_UART_Buffer[3];

    // Only accept directional buttons
    if (button < BUTTON_UP || button > BUTTON_RIGHT)
    {
        return;
    }

    // Button pressed
    if (pressed == '1')
    {
        // Prevent movement during engine startup
        if (Vehicle_Sound_GetState() == ENGINE_STARTUP ||
            Vehicle_Sound_GetState() == ENGINE_OFF)
        {
            return;
        }

        // Ignore duplicate button presses
        if (active_button == button)
        {
            return;
        }

        switch (button)
        {
            case BUTTON_UP:
                Motor_Forward(DRIVE_PWM, DRIVE_PWM);
                break;

            case BUTTON_DOWN:
                Motor_Backward(DRIVE_PWM, DRIVE_PWM);
                break;

            case BUTTON_LEFT:
                Motor_Left(DRIVE_PWM, DRIVE_PWM);
                break;

            case BUTTON_RIGHT:
                Motor_Right(DRIVE_PWM, DRIVE_PWM);
                break;

            default:
                return;
        }

        active_button = button;
        motor_running = 1;
        drive_start_ms = control_ms;

        Vehicle_Sound_SetState(ENGINE_ACCELERATION);
    }

    // Button released
    else if (pressed == '0')
    {
        if (active_button == button)
        {
            Stop_Vehicle();

            active_button = 0;
        }
    }
}

void Vehicle_Safety_Update(void)
{
    if (motor_running)
    {
        uint32_t elapsed_ms = control_ms - drive_start_ms;

        if (elapsed_ms >= DRIVE_TIMEOUT_MS)
        {
            Stop_Vehicle();
        }
    }
}

void Vehicle_Lights_Update(void)
{
    Engine_State_t state = Vehicle_Sound_GetState();

    switch (state)
    {
        case ENGINE_OFF:
            Headlights_Output(0);
            Brake_Lights_Output(0);
            break;

        case ENGINE_STARTUP:
        case ENGINE_IDLE:
        case ENGINE_ACCELERATION:
            Headlights_Output(1);
            Brake_Lights_Output(0);
            break;

        case ENGINE_DECELERATION:
            Headlights_Output(1);
            Brake_Lights_Output(1);
            break;

        default:
            Headlights_Output(0);
            Brake_Lights_Output(0);
            break;
    }
}

int main()
{
    DisableInterrupts();

    Clock_Init48MHz();

    Motor_Init();

    Motor_Stop();

    LED1_Init();

    Chassis_Board_LEDs_Init();

    EUSCI_A0_UART_Init_Printf();

    DFPlayer_Init();

    BLE_UART_Init();

    SysTick_Interrupt_Init(
        SYSTICK_INT_NUM_CLK_CYCLES,
        SYSTICK_INT_PRIORITY
    );

    EnableInterrupts();

    Clock_Delay1ms(1000);

    BLE_UART_Reset();

    BLE_UART_OutString("BLE UART Active\r\n");

    Clock_Delay1ms(1000);

    char BLE_UART_Buffer[BLE_UART_BUFFER_SIZE] = {0};

    // Discard any startup or reset responses
    uint8_t unused_data;

    while (BLE_UART_TryInChar(&unused_data));

    Vehicle_Sound_Init();

    printf("\nF1 Vehicle Control System\n");
    printf("-------------------------\n");
    printf("Bluetooth Controller Ready\n");
    printf("UP    - Forward\n");
    printf("DOWN  - Backward\n");
    printf("LEFT  - Turn Left\n");
    printf("RIGHT - Turn Right\n");
    printf("Motor Safety Timeout: 2000 ms\n");

    while (1)
    {
        // Check motor safety timer
        Vehicle_Safety_Update();

        // Check for Bluetooth controller packets
        int packet_size = BLE_UART_TryInPacket(
            BLE_UART_Buffer,
            BLE_UART_BUFFER_SIZE
        );

        if (packet_size == BLE_PACKET_SIZE)
        {
            Decode_Controller_Packet(BLE_UART_Buffer);
        }

        // Update the engine sound FSM
        Vehicle_Sound_Update();

        // Update Lights
        Vehicle_Lights_Update();

        static int previous_state = -1;

        Engine_State_t state = Vehicle_Sound_GetState();

        if (previous_state != (int)state)
        {
            printf("Engine State: %d\n", (int)state);
            previous_state = (int)state;
        }

        // DFPlayer playback indicator
        if (DFPlayer_IsPlaying())
        {
            LED1_Output(RED_LED_ON);
        }
        else
        {
            LED1_Output(RED_LED_OFF);
        }
    }
}
