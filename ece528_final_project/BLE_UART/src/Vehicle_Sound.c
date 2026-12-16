/*
 * Vehicle_Sound.c
 *
 *  Created on: Dec 1, 2026
 *      Author: Daniel
 */

#include "../inc/Vehicle_Sound.h"

#define SOUND_SETTLE_TIME_MS  100
#define SOUND_TIMEOUT_MS      2000

static Engine_State_t current_state = ENGINE_OFF;
static volatile uint32_t sound_ms = 0;
static uint32_t phase_start_ms = 0;

typedef enum
{
    PLAYBACK_NONE,
    WAIT_FOR_STOP,
    WAIT_FOR_START,
    WAIT_FOR_END
} Playback_Phase_t;

static Playback_Phase_t playback_phase = PLAYBACK_NONE;

void Vehicle_Sound_Init(){
    current_state = ENGINE_OFF;
    Vehicle_Sound_SetState(ENGINE_STARTUP);
}

void Vehicle_Sound_Update(void)
{
    uint32_t elapsed_ms = sound_ms - phase_start_ms;

    switch (playback_phase)
    {
        case WAIT_FOR_STOP:

            if (elapsed_ms >= SOUND_SETTLE_TIME_MS
                && !DFPlayer_IsPlaying())
            {
                if (current_state == ENGINE_STARTUP)
                {
                    DFPlayer_Play(SOUND_STARTUP);
                }
                else if (current_state == ENGINE_DECELERATION)
                {
                    DFPlayer_Play(SOUND_DECELERATION);
                }

                phase_start_ms = sound_ms;
                playback_phase = WAIT_FOR_START;
            }
            else if (elapsed_ms >= SOUND_TIMEOUT_MS)
            {
                Vehicle_Sound_SetState(ENGINE_OFF);
            }

            break;

        case WAIT_FOR_START:

            if (DFPlayer_IsPlaying())
            {
                playback_phase = WAIT_FOR_END;
            }
            else if (elapsed_ms >= SOUND_TIMEOUT_MS)
            {
                Vehicle_Sound_SetState(ENGINE_OFF);
            }

            break;

        case WAIT_FOR_END:

            if (!DFPlayer_IsPlaying())
            {
                Vehicle_Sound_SetState(ENGINE_IDLE);
            }

            break;

        case PLAYBACK_NONE:
        default:
            break;
    }
}

void Vehicle_Sound_SetState(Engine_State_t state){
    if(current_state == state){
        return;
    }

    current_state = state;
    playback_phase = PLAYBACK_NONE;

    switch(current_state){
    case ENGINE_OFF:
        DFPlayer_Stop();
        break;
    case ENGINE_STARTUP:
    case ENGINE_DECELERATION:
        DFPlayer_Stop();
        phase_start_ms = sound_ms;
        playback_phase = WAIT_FOR_STOP;
        break;
    case ENGINE_IDLE:
        DFPlayer_Loop(SOUND_IDLE);
        break;
    case ENGINE_ACCELERATION:
        DFPlayer_Loop(SOUND_ACCELERATION);
        break;
    default:
        break;
    }
}

Engine_State_t Vehicle_Sound_GetState(){
    return current_state;
}

void Vehicle_Sound_Tick(){
    sound_ms++;
}
