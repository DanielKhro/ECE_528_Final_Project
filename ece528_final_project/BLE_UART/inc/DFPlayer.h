/*
 * DFPlayer.h
 *
 *  Created on: Dec 8, 2026
 *      Author: Daniel Khrlobian
 */

#ifndef INC_DFPLAYER_H_
#define INC_DFPLAYER_H_

#include <stdint.h>

// DFPlayer command definitions
#define DFPLAYER_CMD_VOLUME      0x06
#define DFPLAYER_CMD_DEVICE      0x09
#define DFPLAYER_CMD_RESUME      0x0D
#define DFPLAYER_CMD_PAUSE       0x0E
#define DFPLAYER_CMD_LOOP        0x08

// DFRobot Official library commands
#define DFPLAYER_CMD_PLAY        0x03
#define DFPLAYER_CMD_STOP        0x16

// Audio Tracks
#define SOUND_STARTUP       1
#define SOUND_IDLE          2
#define SOUND_ACCELERATION  3
#define SOUND_DECELERATION  4

#define DFPLAYER_DEVICE_SD       0x02
#define DFPLAYER_PACKET_SIZE     10
#define DFPLAYER_MAX_VOLUME      30

void DFPlayer_Init(void);

void DFPlayer_SendCommand(uint8_t command, uint16_t parameter);

void DFPlayer_Play(uint16_t track);

void DFPlayer_SetVolume(uint8_t volume);

void DFPlayer_Pause(void);

void DFPlayer_Resume(void);

void DFPlayer_Stop(void);

void DFPlayer_Loop(uint16_t track);

void DFPlayer_BUSY_Init(void);

uint8_t DFPlayer_IsPlaying(void);

#endif /* INC_DFPLAYER_H_ */
