// FIFO1.c
// Runs on any microcontroller
// Provide functions that implement the Software FiFo Buffer
// Last Modified: July 19, 2025
// Student names: change this to your names or look very silly
// Last modification date: change this to the last modification date or look very silly
#include <stdint.h>


// Declare state variables for FiFo
//        size, buffer, put and get indexes
uint32_t PutI;
 uint32_t GetI;
 #define FIFOSize 16
 char FIFO1[FIFOSize];
// *********** Fifo1_Init**********
// Initializes a software FIFO1 of a
// fixed size and sets up indexes for
// put and get operations
void Fifo1_Init(){
//Complete this
uint32_t PutI=0;
uint32_t GetI=0;
char FIFO1[FIFOSize];

}

// *********** Fifo1_Put**********
// Adds an element to the FIFO1
// Input: data is character to be inserted
// Output: 1 for success, data properly saved
//         0 for failure, FIFO1 is full
uint32_t Fifo1_Put(char data){
  //Complete this routine
  if((PutI+1)%FIFOSize==GetI) {
    return 0; // full
  }
   FIFO1[PutI] = data;
  PutI=(PutI+1)%FIFOSize;
  return 1; // replace this line with your solution

}

// *********** Fifo1_Get**********
// Gets an element from the FIFO1
// Input: none
// Output: If the FIFO1 is empty return 0
//         If the FIFO1 has data, remove it, and return it
char Fifo1_Get(void){
  char data;
  if(PutI==GetI) {
    return 0; // means it is full
  }
  data=FIFO1[GetI];
  GetI=(GetI+1)%FIFOSize;
   return data; // replace this line with your solution
}



