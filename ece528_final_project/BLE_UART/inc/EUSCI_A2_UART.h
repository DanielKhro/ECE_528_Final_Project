/*
 * EUSCI_A2_UART.h
 *
 *  Created on: Dec 8, 2026
 *      Author: ajmix
 */

#ifndef INC_EUSCI_A2_UART_H_
#define INC_EUSCI_A2_UART_H_

#include <stdint.h>
#include "msp.h"

void EUSCI_A2_UART_Init(void);
uint8_t EUSCI_A2_UART_InChar(void);
void EUSCI_A2_UART_OutChar(uint8_t data);

#endif /* INC_EUSCI_A2_UART_H_ */
