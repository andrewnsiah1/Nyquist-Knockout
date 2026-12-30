/*
 * LED.c
 *
 *  Created on: Nov 5, 2023
 *      Author:
 */
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
// LaunchPad.h defines all the indices into the PINCM table

// initialize your LEDs
// LIGHTS ARE PB1 = green and PB2 = red
//negative is closest to LED 

void LED_Init(void){
    // write this
  IOMUX->SECCFG.PINCM[PB1INDEX] = 0x00000081; // regular output
  GPIOB->DOE31_0 |= 0x02; // enable
    IOMUX->SECCFG.PINCM[PB2INDEX]=0x81;
  GPIOB->DOE31_0 |= 0x04; // enable

    
}
// data specifies which LED to turn on
void LED_On(uint32_t data){
    // write this
    // use DOUTSET31_0 register so it does not interfere with other GPIO
     GPIOB->DOUTSET31_0 = data;

}

// data specifies which LED to turn off
void LED_Off(uint32_t data){
    // write this
    // use DOUTCLR31_0 register so it does not interfere with other GPIO
      GPIOB->DOUTCLR31_0 = data;

}

// data specifies which LED to toggle
void LED_Toggle(uint32_t data){
    // write this
    // use DOUTTGL31_0 register so it does not interfere with other GPIO
 GPIOB->DOUTTGL31_0 ^=data;
}