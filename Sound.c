// Sound.c
// Runs on MSPM0
// Sound assets in sounds/sounds.h
// your name
// your data 
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "Sound.h"
#include "sounds/sounds.h"
#include "../inc/DAC5.h"
#include "../inc/Timer.h"
uint32_t soundcount;
const uint8_t *SoundPt;

void SysTick_IntArm(uint32_t period, uint32_t priority){
  DAC5_Init();
  soundcount = 0;
  SysTick->CTRL =0;
  SysTick->LOAD = period-1;
  SysTick->VAL = 0;
  SCB->SHP[1] = (SCB->SHP[1] & ~0xC0000000) | priority;
  //SysTick->CTRL =0x07;
  // write this
}

// initialize a 11kHz SysTick, however no sound should be started
// initialize any global variables
// Initialize the 5-bit DAC

void Sound_Init(void){
// write this
  uint32_t period = 80000000/32/11000;
  SysTick_IntArm(period, 1);
 
}


void SysTick_Handler(void){ // called at 11 kHz
  // output one value to DAC if a sound is active
    // output one value to DAC if a sound is active
   if(soundcount >0){
    DAC5_Out(*SoundPt);
    SoundPt++;
    soundcount--;
   }else {
    SysTick->CTRL = 0;
   }
}



//******* Sound_Start ************
// This function does not output to the DAC. 
// Rather, it sets a pointer and counter, and then enables the SysTick interrupt.
// It starts the sound, and the SysTick ISR does the output
// feel free to change the parameters
// Sound should play once and stop
// Input: pt is a pointer to an array of DAC outputs
//        count is the length of the array
// Output: none
// special cases: as you wish to implement

 
 void Sound_Start(const uint8_t *pt, uint32_t count){
// write this
  SoundPt = pt;
  soundcount = count;
  SysTick->CTRL =0x07;
}


void Sound_Killed(void){
// write this

}

void Sound_ChinPunch(void) {
  //Sound_Start(ChinPunch, uint32_t count);
}
void Sound_ChinGrunt(void) { 
  Sound_Start(ChinGrunt, 13552);
}
void Sound_ValvanoPunch(void) {
Sound_Start(ValvanoPunch,19696);
}
void Sound_ValvanoGrunt(void) { 
    //Sound_Start(ValvanoGrunt, uint32_t count);

}
  
void Sound_YerraballiPunch(void) {
      //Sound_Start(YerraballiPunch, uint32_t count);

}
void Sound_YerraballiGrunt(void) { 
    //Sound_Start(YerraballiGrunt, uint32_t count);
  
}

void Sound_PlayerGrunt(void) { 
 Sound_Start(PlayerGrunt, 4096);
}
void Sound_PlayerPunch(void) { 
  Sound_Start(PlayerPunch, 13552);
  
}
void Sound_Explosion(void){
// write this

}

void Sound_Fastinvader1(void){

}
void Sound_Fastinvader2(void){

}
void Sound_Fastinvader3(void){

}
void Sound_Fastinvader4(void){

}
void Sound_Highpitch(void){

}

