/*
 * Vehicle_Sound.h
 *
 *  Created on: Dec 1, 2026
 *      Author: Daniel
 */

#ifndef INC_VEHICLE_SOUND_H_
#define INC_VEHICLE_SOUND_H_

#include <stdint.h>
#include "DFPlayer.h"

typedef enum
{
    ENGINE_OFF,
    ENGINE_STARTUP,
    ENGINE_IDLE,
    ENGINE_ACCELERATION,
    ENGINE_DECELERATION
} Engine_State_t;

void Vehicle_Sound_Init(void);

void Vehicle_Sound_SetState(Engine_State_t state);

void Vehicle_Sound_Update(void);

Engine_State_t Vehicle_Sound_GetState(void);

void Vehicle_Sound_Tick(void);

#endif /* INC_VEHICLE_SOUND_H_ */
