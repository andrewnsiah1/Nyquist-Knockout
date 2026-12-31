// Dump.c
// Your solution to ECE319K Lab 3 Spring 2026
// Author: Your name
// Last Modified: Your date


#include <ti/devices/msp/msp.h>
#include "../inc/Timer.h"
#define MAXBUF 50
uint32_t DataBuffer[MAXBUF];
uint32_t TimeBuffer[MAXBUF];
uint32_t DebugCnt; // 0 to MAXBUF (0 is empty, MAXBUF is full)

// *****Debug_Init******
// Initializes your index or pointer.
// Input: none
// Output:none
void Debug_Init(void){
  TimerG12_Init();
  DebugCnt=0;
}

// *****Debug_Dump******
// Records one data and one time into the two arrays.
// Input: data is value to store in DataBuffer
// Output: 1 for success, 0 for failure (buffers full)
uint32_t Debug_Dump(uint32_t data){
// students write this for Lab 3
// The software simply reads TIMG12->COUNTERREGS.CTR to get the current time in bus cycles.
if (DebugCnt==MAXBUF){
return 0; // if it is at MAXBUFF return unsuccessful
}
DataBuffer[DebugCnt] = data; // store data in Databuffer[i]
TimeBuffer[DebugCnt] = TIMG12->COUNTERREGS.CTR; // store Timer in Timerbuffer[i]
DebugCnt++; // increment DebugCnt
  return 1; // success
}
// *****Debug_Dump2******
// Always record data and time on the first call to Debug_Dump2
// However, after the first call
//    Records one data and one time into the two arrays, only if the data is different from the previous call.
//    Do not record data or time if the data is the same as the data from the previous call
// Input: data is value to store in DataBuffer
// Output: 1 for success (saved or skipped), 0 for failure (buffers full)
uint32_t Debug_Dump2(uint32_t data){
// students write this for Lab 3
// The software simply reads TIMG12->COUNTERREGS.CTR to get the current time in bus cycles.
  
  return 1; // success
}

// *****Debug_Period******
// Calculate period of the recorded data using mask
// Input: mask specifies which bit(s) to observe
// Output: period in bus cycles
// Period is defined as rising edge (low to high) to the next rising edge.
// Return 0 if there is not enough collected data to calculate period .
uint32_t Debug_Period(uint32_t mask){
// students write this for Lab 3
// This function should not alter the recorded data.
// AND each recorded data with mask,
//    if nonzero the signal is considered high.
//    if zero, the signal is considered low.
 uint32_t PreviousIndex=-1; // variable to showcase the last index; initialize to negative 1 when code is first being run to show we don't have a previous when loop first goes through
 uint32_t PeriodNumber = 0; // number of periods in the databuffer
 uint32_t TotalTime=0; // initialize a variable that we're going to use for buffer time subtraction
 for (int i=0; i<DebugCnt; i++) { //loop to go through data entries 
  if(PreviousIndex == -1) {
    if((mask & DataBuffer[i]) != 0) // if input is pressed then turn this index to show it's high 
      PreviousIndex=i;
  }
    else if (((mask & DataBuffer[i]) != 0) && ((mask & DataBuffer[i-1])==0)) { // look for falling edge 
      TotalTime= TotalTime + (TimeBuffer[PreviousIndex] - TimeBuffer[i]); // total time gets added with the time of that period 
      PeriodNumber++; // number of periods gets incremented
      PreviousIndex=i; // now the new previous index is i value
    
    }
  }
  if (PeriodNumber==0) {
    return 0;
  }
  return TotalTime/PeriodNumber; // divide total time by period number to get the average period
}


// *****Debug_Duty******
// Calculate duty cycle of the recorded data using mask
// Input: mask specifies which bit(s) to observe
// Output: period in percent (0 to 100)
// Period is defined as rising edge (low to high) to the next rising edge.
// High is defined as rising edge (low to high) to the next falling edge.
// Duty cycle is (100*High)/Period
// Return 0 if there is not enough collected data to calculate duty cycle.
uint32_t Debug_Duty(uint32_t mask){
// students write this for Lab 3
// This function should not alter the recorded data.
// AND each recorded data with mask,
//    if nonzero the signal is considered high.
//    if zero, the signal is considered low.
int32_t HighToLow=-1;
int32_t LowToHigh=-1;
int32_t LowToHigh2=-1;
int32_t isFirst=0;
uint32_t PulseWidth=0;
uint32_t totalPeriod = 0 ;
uint32_t totalPulse = 0;
uint32_t AverageDuty = 0;
 for(int i=0; i<DebugCnt-1;i++){
 uint32_t currentsig= mask & DataBuffer[i];
 uint32_t nextsig = mask & DataBuffer[i+1];

 if ((currentsig ==0) && (nextsig !=0)) {
  if (isFirst==0) {
    LowToHigh=i+1;
    isFirst=1;
  }
  else if(HighToLow != -1 && LowToHigh2==-1) {
    LowToHigh2= i+1;
  }
 }
 if((currentsig != 0 ) && (nextsig==0) && (HighToLow==-1) && (isFirst==1)) {
  HighToLow=i+1;
 }
if ((LowToHigh!=-1) && (HighToLow!=-1) && (LowToHigh2!=-1) ) {
  totalPulse+= TimeBuffer[LowToHigh]-TimeBuffer[HighToLow];
  totalPeriod+= TimeBuffer[LowToHigh]- TimeBuffer[LowToHigh2];
  LowToHigh=LowToHigh2;
  HighToLow=-1;
  LowToHigh2=-1;
  isFirst=0;
 }
}
if (totalPeriod==0) {
  return 0;
}
AverageDuty = (totalPulse*100)/totalPeriod;
return AverageDuty; // average duty cycle in percent
}
// Lab2 specific debugging code
uint32_t Theperiod;
void Dump(void){
  uint32_t out = GPIOB->DOUT31_0&0x0070000; // PB18-PB16 outputs
  uint32_t in = GPIOB->DIN31_0&0x0F;        // PB3-PB0 inputs
  uint32_t data = out|in;                   // PB18-PB16, PB3-PB0
  uint32_t result = Debug_Dump(data);       // calls your Lab3 function
  if(result == 0){ // 0 means full
    Theperiod = Debug_Duty(1<<17);        // calls your Lab3 function
//__asm volatile("bkpt; \n"); // breakpoint here
// observe Theperiod
Debug_Init();
  }
}




