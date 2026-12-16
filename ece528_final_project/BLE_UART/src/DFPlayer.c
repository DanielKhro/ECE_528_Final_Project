/*
 * DFPlayer.c
 *
 *  Created on: Dec 8, 2026
 *      Author: Daniel Khrlobian
 */

#include "../inc/DFPlayer.h"
#include "../inc/EUSCI_A2_UART.h"
#include "../inc/Clock.h"
#include <stdio.h>

void DFPlayer_SendCommand(uint8_t command, uint16_t parameter){
    uint8_t packet[DFPLAYER_PACKET_SIZE];
    uint16_t checksum = 0;

    packet[0] = 0x7E; // Start
    packet[1] = 0xFF; // Version
    packet[2] = 0x06; // Length
    packet[3] = command; // Requested action
    packet[4] = 0x00;    // Feedback disabled
    packet[5] = (uint8_t)(parameter >> 8);
    packet[6] = (uint8_t)(parameter & 0xFF);

    // Checksum
    for (int i = 1; i <= 6; i++){
        checksum += packet[i];
    }

    checksum = (uint16_t)(~checksum + 1);
    packet[7] = (uint8_t)(checksum >> 8);
    packet[8] = (uint8_t)(checksum & 0xFF);
    packet[9] = 0xEF; //End bit

    printf("DFPlayer Packet: ");

    for (int i = 0; i < DFPLAYER_PACKET_SIZE; i++)
    {
        printf("%02X ", (unsigned int)packet[i]);
    }

    printf("\n");

    for (int j = 0; j <= DFPLAYER_PACKET_SIZE; j++){
        EUSCI_A2_UART_OutChar(packet[j]);
    }

    Clock_Delay1ms(20);
}

void DFPlayer_Init(){
    EUSCI_A2_UART_Init();

    DFPlayer_BUSY_Init();

    Clock_Delay1ms(3000);

    DFPlayer_SendCommand(DFPLAYER_CMD_DEVICE, DFPLAYER_DEVICE_SD);

    Clock_Delay1ms(200);

    DFPlayer_SetVolume(25);
}

void DFPlayer_BUSY_Init(){
    P6SEL0 &= ~0x01;
    P6SEL1 &= ~0x01;
    P6DIR  &= ~0x01;
    P6REN  &= ~0x01;
}

uint8_t DFPlayer_IsPlaying(void){
    if ((P6->IN & 0x01) == 0){
        return 1;
    }
    else{
        return 0;
    }
}
void DFPlayer_SetVolume(uint8_t volume){
    if (volume > DFPLAYER_MAX_VOLUME){
        volume = DFPLAYER_MAX_VOLUME;
    }
    DFPlayer_SendCommand(DFPLAYER_CMD_VOLUME, volume);
}

void DFPlayer_Resume(){
    DFPlayer_SendCommand(DFPLAYER_CMD_RESUME, 0);
}

void DFPlayer_Pause(){
    DFPlayer_SendCommand(DFPLAYER_CMD_PAUSE, 0);
}

void DFPlayer_Play(uint16_t track){
    DFPlayer_SendCommand(DFPLAYER_CMD_PLAY, track);
}

void DFPlayer_Stop(){
    DFPlayer_SendCommand(DFPLAYER_CMD_STOP, 0);
}

void DFPlayer_Loop(uint16_t track){
    DFPlayer_SendCommand(DFPLAYER_CMD_LOOP, track);
}
