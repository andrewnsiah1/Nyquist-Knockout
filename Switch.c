/*
 * Switch.c
 *
 *  Created on: January 12, 2026
 *      Author:
 */
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
// LaunchPad.h defines all the indices into the PINCM table
void Switch_Init(void){
    // write this
  IOMUX->SECCFG.PINCM[PB13INDEX] = 0x81;
  IOMUX->SECCFG.PINCM[PB16INDEX] = 0x00040081;
  IOMUX->SECCFG.PINCM[PB17INDEX] = 0x00040081;
 
 
}

// return current state of switches
uint32_t Switch_In(void){
    // write this
    uint32_t sensors= GPIOB->DIN31_0&0x30000;
    sensors=sensors>>16;
  return sensors; // replace this line
}
