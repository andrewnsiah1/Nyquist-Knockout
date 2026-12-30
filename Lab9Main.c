// Lab9Main.c
// Runs on MSPM0G3507
// Lab 9 ECE319K
// Your name
// Last Modified: January 12, 2026

#include <stdio.h>
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/TExaS.h"
#include "../inc/Timer.h"
#include "../inc/ADC1.h"
#include "../inc/DAC5.h"
#include "../inc/Arabic.h"
#include "SmallFont.h"
#include "LED.h"
#include "Switch.h"
#include "Sound.h"
#include "images/images.h"
// ****note to ECE319K students****
// the data sheet says the ADC does not work when clock is 80 MHz
// however, the ADC seems to work on my boards at 80 MHz
// I suggest you try 80MHz, but if it doesn't work, switch to 40MHz
#define Rlight 4
#define Glight 2
#define FIX 7
#define ANIMSPEED 5
struct sprite {
int32_t x; // 0 to 127*FIX
int32_t y; // 0 to 159*FIX
uint8_t directionFacing; // 0 is right, 1 is left, 2 is up, 3 is down
const unsigned short *image;
const unsigned short *black; 
uint32_t height;
uint32_t width;
uint8_t healthValue;
uint32_t damage;
int32_t vx, vy; // pixels per frame 2**-7 pixels
};
typedef struct sprite sprite_t;

struct Character{
  const char *name;
  uint32_t oldx, oldy, x, y;
  uint8_t life;
  uint8_t damage;
  const uint16_t *image;
  const uint16_t directionFacing;
  uint32_t size; //x * y
  uint8_t specialDamage;
  int8_t dx;
  int8_t dy;
  const unsigned short **frames;  // pointer to this enemy's frame array
  uint32_t xTimer;  //how often either their x changes or their y changes
  uint32_t yTimer;
};
typedef struct Character Character_t;
Character_t enemyList[4] = {
  {"Chin", 20, 20, (20<<FIX), (64<<FIX), 50, 2, Idle_Template,
  0, 32, 0, 1, 1},
  {"Yerraballi", 20, 20, (20<<FIX), (84<<FIX), 60, 3, Punch_Template,
  1, 32, 0, 1, 1},
  {"Valvano", 20, 20, (20<<FIX), (100<<FIX), 70, 4, SpecialKick_Template,
  0, 32, 0, 1, 1},

};  //store attributes so easy to change


sprite_t player;
uint32_t animFrame = 0;      // current frame index within the animation
uint32_t animTimer = 0;      // counts ISR ticks between frame advances
uint8_t animating = 0;       // 1 if currently in an animation
uint8_t animType = 0;        // 0=walkR, 1=walkL, 2=punchR, 3=punchL, 4=kickR, 5=kickL
uint32_t lastX;
uint8_t currentEnemy = 0;   // which enemy is active
uint8_t winGame = 0;
uint8_t gameOver = 0;
uint8_t enemyCoolDown = 0;
uint32_t lastY;
uint32_t score;
uint32_t PlayerMoveFlag;
uint32_t ConvertedDataY;
uint32_t ConvertedDataX;
uint32_t enemyAnimFrame[4];   // current frame index per enemy
uint32_t enemyAnimTimer[4];   // ISR ticks between frame advances per enemy
uint8_t  enemyAnimating[4];   // 1 if enemy is currently animating
uint8_t  enemyAnimType[4];    // 0=walkR, 1=walkL, 2=punchR, 3=punchL, 4=kickR, 5=kickL
uint32_t enemyMoveFlag = 0;
uint32_t buttonPress;
uint32_t numPunches;
uint32_t lastPress;
uint32_t playerPunchFlag;
uint32_t specialPunchFlag;
uint32_t playerOldX;
uint32_t playerOldY;
uint32_t enemyOldX[4];  // previous x per enemy
uint32_t enemyOldY[4];  // previous y per enemy
// 0-3 is Right Walk
//4-6 is Right Punch
//7-9 is Right Kick
//10-13 Left Walk
//14-16 Left Punch
//17-19 Left Kick
const unsigned short *All[20]= {    Frame1Walk_Template, Frame2Walk_Template, Frame3Walk_Template, Idle_Template, 
HandsUp_Template, Punch_Template, Idle_Template, 
HandsUp_Template, SpecialKick_Template, Idle_Template,  
Frame1WalkL_Template, Frame2WalkL_Template, Frame3WalkL_Template, IdleL_Template,
IdleL_Template, IdleL_Template, IdleL_Template, 
IdleL_Template, IdleL_Template, IdleL_Template };

// walkR(0-3), punchR(4-6), kickR(7-9), walkL(10-13), punchL(14-16), kickL(17-19)
/*const unsigned short *HoltFrames[20] = {
  Holt_Walk1, Holt_Walk2, Holt_Walk3, Holt_Idle,          // 0-3  walk right
  Holt_HandsUp, Holt_Punch, Holt_Idle,                     // 4-6  punch right
  Holt_HandsUp, Holt_Kick, Holt_Idle,                      // 7-9  kick right
  Holt_Walk1L, Holt_Walk2L, Holt_Walk3L, Holt_IdleL,      // 10-13 walk left
  Holt_HandsUpL, Holt_PunchL, Holt_IdleL,                  // 14-16 punch left
  Holt_HandsUpL, Holt_KickL, Holt_IdleL                    // 17-19 kick left
};
*/
const unsigned short *ChinFrames[20] = {
  Chin_Walk1, Chin_Walk2, Chin_Walk3, Chin_Idle,
  Chin_HandsUp, Chin_Punch, Chin_Idle,
  Chin_HandsUp, Chin_Kick, Chin_Idle,
  Chin_Walk1L, Chin_Walk2L, Chin_Walk3L, Chin_IdleL,
  Chin_IdleL, Chin_IdleL, Chin_IdleL,
  Chin_IdleL, Chin_IdleL, Chin_IdleL
};

const unsigned short *YerraballiFrames[20] = {
  Yerraballi_Walk1, Yerraballi_Walk2, Yerraballi_Walk3, Yerraballi_Idle,
  Yerraballi_HandsUp, Yerraballi_Punch, Yerraballi_Idle,
  Yerraballi_HandsUp, Yerraballi_Kick, Yerraballi_Idle,
  Yerraballi_Walk1L, Yerraballi_Walk2L, Yerraballi_Walk3L, Yerraballi_IdleL,
  Yerraballi_IdleL, Yerraballi_IdleL, Yerraballi_IdleL,
  Yerraballi_IdleL, Yerraballi_IdleL, Yerraballi_IdleL
};

const unsigned short *ValvanoFrames[20] = {
  Valvano_Walk1, Valvano_Walk2, Valvano_Walk3, Valvano_Idle,
  Valvano_HandsUp, Valvano_Punch, Valvano_Idle,
  Valvano_HandsUp, Valvano_Kick, Valvano_Idle,
  Valvano_Walk1L, Valvano_Walk2L, Valvano_Walk3L, Valvano_IdleL,
  Valvano_IdleL, Valvano_IdleL, Valvano_IdleL,
  Valvano_IdleL, Valvano_IdleL, Valvano_IdleL
};


const unsigned short **EnemyFrames[3] = {
   ChinFrames, YerraballiFrames, ValvanoFrames
};
void SpriteInit(void) {
player.directionFacing=0;
player.black=Black;
player.height=32;
player.width=32;
player.healthValue=100;
player.vx=(128*707)/1000;
player.vy= -(160*707)/1000;
player.x=0<<FIX;
player.y=32<<FIX;
playerOldX = player.x;
playerOldY=player.y;
lastX=0<<FIX;
lastY=32<<FIX;
player.damage = 2;
score=0;
}

uint32_t M=1;
uint32_t Random32(void){
  M = 1664525*M+1013904223;
  return M;
}
uint32_t Random(uint32_t n){
  return (Random32()>>16)%n;
}
 void EnemyInit(void) {
  int8_t xSpeeds[] = {-2, -1, 1, 2};
  int8_t ySpeeds[] = {-2, -1, 1, 2};
  for(int i = 0; i < 3; i++) {
    enemyList[i].dx = xSpeeds[Random(4)];
    enemyList[i].dy = ySpeeds[Random(4)];
    enemyList[i].x  = (10 + i * 20) << FIX;
    enemyList[i].xTimer = Random(30) + 10;
    enemyList[i].yTimer = Random(30) + 10;
    enemyList[i].frames = EnemyFrames[i];  // assign frame lookup table
    // zero out animation state
    enemyAnimFrame[i]  = 0;
    enemyAnimTimer[i]  = 0;
    enemyAnimating[i]  = 0;
    enemyAnimType[i]   = 0;
    enemyOldX[i]=enemyList[i].x;
    enemyOldY[i]=enemyList[i].y;
  }
}
void Draw(void) { // this is a long process and must be in main
  if(player.healthValue != 0) {
    // only erase if the player actually moved to avoid unnecessary flicker
    if((playerOldX != player.x) || (playerOldY != player.y)) {
      ST7735_DrawBitmap(playerOldX >> FIX, playerOldY >> FIX,
                        Black, player.height, player.width); // erase old position
    }
    ST7735_DrawBitmapTransparent(player.x >> FIX, player.y >> FIX,
                      player.image, player.height, player.width, 0xFFFF); // draw new frame
    // save position for next erase
    playerOldX = player.x;
    playerOldY = player.y;
  }
  else{
    ST7735_DrawBitmap(player.x>>FIX, player.y>>FIX, Black, player.height, player.width);
}
}
void overlap(void) {
  if(currentEnemy >= 3) return;
  Character_t *enemy = &enemyList[currentEnemy];
  if(enemy->life == 0) return;

  int32_t dx = (player.x >> FIX) - (enemy->x >> FIX);
  int32_t dy = (player.y >> FIX) - (enemy->y >> FIX);
  if(dx < 0) dx = -dx;
  if(dy < 0) dy = -dy;

  if(dx < 32 && dy < 32) {  // sprites overlap
    if(playerPunchFlag || specialPunchFlag) {
uint8_t dmg;
if(specialPunchFlag) {
    dmg = 20;
} else {
    dmg = player.damage;
}      if(enemy->life <= dmg) {
        enemy->life = 0;
        Sound_PlayerPunch();
        ST7735_DrawBitmap(enemy->x >> FIX, enemy->y >> FIX,
                          Black, enemy->size, enemy->size); // erase dead enemy
        currentEnemy++;
        if(currentEnemy >= 3) winGame = 1;
      } else {
        enemy->life -= dmg;
        score+=5;
        Sound_PlayerPunch();
      }
    } else {
      // enemy hits player
      if(enemyCoolDown == 0) {
        if(player.healthValue <= enemy->damage) {
          player.healthValue = 0;
          gameOver = 1;
          Sound_PlayerGrunt();
          LED_On(Rlight);
          LED_Off(Glight);
          LED_Off(Rlight);
        } else {
          player.healthValue -= enemy->damage;
          enemyCoolDown = 10;
         Sound_PlayerGrunt();
          LED_On(Rlight);
          LED_Off(Glight);
          LED_Off(Rlight);
        }
      }
    }
  }
  if(enemyCoolDown > 0) enemyCoolDown--;
}
void DrawHealth(void) {
  ST7735_SetCursor(0, 0);
  ST7735_OutString("P:");
  ST7735_OutUDec(player.healthValue);
  ST7735_OutString("   ");

  for(int i = 0; i < 3; i++) {
    ST7735_SetCursor(0, i + 1);   // rows 1, 2, 3 — set BEFORE printing
    ST7735_OutChar(enemyList[i].name[0]);
    ST7735_OutChar(':');
    ST7735_OutUDec(enemyList[i].life);
    ST7735_OutString("   ");      // clear leftover digits
  }
}
  #define DEADZONE (2<<FIX)
#define STRONG (2<<FIX)

void playerPunch(void) {
  if(playerPunchFlag == 1 && player.healthValue != 0) {
    playerPunchFlag = 0;
    animating = 1;
    animFrame = 0;
    animTimer = 0;
    animType = 2;
    numPunches++;
    lastPress = 0;
  }

  if(specialPunchFlag == 1 && player.healthValue != 0) {
    specialPunchFlag = 0;
    animating = 1;
    animFrame = 0;
    animTimer = 0;
    animType = 4;
    lastPress = 0;
    numPunches = 0;
  }

  if(animating) {
    if(animType == 2) {
      if(animFrame < 3){
        player.image = All[4 + animFrame];
      } else {
        animating = 0;
        animFrame = 0;
        player.image = Idle_Template;
      }
    }
    else if(animType == 4) {
      if(animFrame < 3){
        player.image = All[7 + animFrame];
      } else {
        animating = 0;
        animFrame = 0;
        player.image = Idle_Template;
      }
    }
  }
}


void Move(void){
  if(player.healthValue != 0 && PlayerMoveFlag == 1){
    int32_t posdy=0;
    int32_t posdx=0;
    int32_t dx = ConvertedDataX - player.x;
    int32_t dy = ConvertedDataY - player.y;

    if(dy<0) { posdy=-dy; } else { posdy=dy; }
    if(dx<0) { posdx=-dx; } else { posdx=dx; }

    if(posdx < DEADZONE) { dx = 0; }
    if(posdy < DEADZONE) { dy = 0; }

    if(!(dx == 0 && dy == 0)){
      if(dx > 0){
        player.directionFacing = 0;
        if(animType == 0 || animType == 1) {
          animating = 1;
          animType = 0;
        }
      } else if(dx < 0){
        player.directionFacing = 1;
        if(animType == 0 || animType == 1) {
          animating = 1;
          animType = 1;
        }
      }

      // only update walk image if not mid punch/kick
      if(animType == 0 || animType == 1) {
        if(player.directionFacing == 0){
          player.image = All[animFrame % 4];
        } else {
          player.image = All[10 + (animFrame % 4)];
        }
      }

      player.x = ConvertedDataX;
      player.y = ConvertedDataY;
    } else {
      if(animType == 0 || animType == 1) {
        animating = 0;
        animFrame = 0;
        if(player.directionFacing == 0){
          player.image = Idle_Template;
        } else {
          player.image = IdleL_Template;
        }
      }
    }

    PlayerMoveFlag = 0;
  }
}
  
void enemyMove(void) {
  if(enemyMoveFlag == 1){
    enemyMoveFlag = 0;
    int8_t speeds[] = {0, -1, 1};

    for(int i = 0; i < 3; i++){
      if(enemyList[i].life == 0) continue; // skip dead enemies

      // --- X movement ---
      int32_t newX = enemyList[i].x + (enemyList[i].dx << FIX);
      if(newX < 0 || newX > ((127 - 32) << FIX)){
        enemyList[i].dx = -enemyList[i].dx; // bounce off wall
        enemyList[i].xTimer = Random(30) + 10;
      } else {
        enemyList[i].x = newX;
      }

      enemyList[i].xTimer--;
      if(enemyList[i].xTimer == 0){
        enemyList[i].dx = speeds[Random(3)];
        enemyList[i].xTimer = Random(30) + 10;
      }

      // --- Y movement ---
      int32_t newY = enemyList[i].y + (enemyList[i].dy << FIX);
      if(newY < (enemyList[i].size << FIX) || newY > (159 << FIX)){
        enemyList[i].dy = -enemyList[i].dy; // bounce off wall
        enemyList[i].yTimer = Random(30) + 10;
      } else {
        enemyList[i].y = newY;
      }

      enemyList[i].yTimer--;
      if(enemyList[i].yTimer == 0){
        enemyList[i].dy = speeds[Random(3)];
        enemyList[i].yTimer = Random(30) + 10;
      }

      // --- pick animation type based on direction ---
      // only switch walk anim if not mid-punch or mid-kick
      if(enemyAnimType[i] == 0 || enemyAnimType[i] == 1){
        if(enemyList[i].dx > 0){
          enemyAnimType[i] = 0; // walk right
          enemyAnimating[i] = 1;
        } else if(enemyList[i].dx < 0){
          enemyAnimType[i] = 1; // walk left
          enemyAnimating[i] = 1;
        } else {
          // dx==0, hold idle frame for current direction
          enemyAnimating[i] = 0;
        }
      }

      // --- pick the actual image from the frame array ---
      // walk right: frames 0-3, walk left: frames 10-13
      // punch/kick slots follow the same layout as the player's All[] array
      // future: set enemyAnimType[i] to 2-5 here when attack logic is added
      if(enemyList[i].dx == 0 && enemyList[i].dy == 0){
        // standing still — show idle
        // directionFacing is stored in the struct but typed uint16_t, use dx as proxy
        enemyList[i].image = enemyList[i].frames[3]; // idle right placeholder
      }
      else if(enemyAnimType[i] == 0){
        // walk right: cycle frames 0-3
        enemyList[i].image = enemyList[i].frames[enemyAnimFrame[i] % 4];
      }
      else if(enemyAnimType[i] == 1){
        // walk left: cycle frames 10-13
        enemyList[i].image = enemyList[i].frames[10 + (enemyAnimFrame[i] % 4)];
      }
      else if(enemyAnimType[i] == 2){
        // punch right: frames 4-6 — set enemyAnimType here when attack triggers
        if(enemyAnimFrame[i] < 3){
          enemyList[i].image = enemyList[i].frames[4 + enemyAnimFrame[i]];
        } else {
          // punch done, return to walk
          enemyAnimType[i] = (enemyList[i].dx >= 0) ? 0 : 1;
          enemyAnimFrame[i] = 0;
          // play enemy grunt sound here
          // Sound_Killed();
        }
      }
      else if(enemyAnimType[i] == 3){
        // punch left: frames 14-16
        if(enemyAnimFrame[i] < 3){
          enemyList[i].image = enemyList[i].frames[14 + enemyAnimFrame[i]];
        } else {
          enemyAnimType[i] = (enemyList[i].dx >= 0) ? 0 : 1;
          enemyAnimFrame[i] = 0;
          // play enemy grunt sound here
          // Sound_Killed();
        }
      }
      else if(enemyAnimType[i] == 4){
        // kick right: frames 7-9
        if(enemyAnimFrame[i] < 3){
          enemyList[i].image = enemyList[i].frames[7 + enemyAnimFrame[i]];
        } else {
          enemyAnimType[i] = (enemyList[i].dx >= 0) ? 0 : 1;
          enemyAnimFrame[i] = 0;
          // play enemy kick sound here
          // Sound_Explosion();
        }
      }
      else if(enemyAnimType[i] == 5){
        // kick left: frames 17-19
        if(enemyAnimFrame[i] < 3){
          enemyList[i].image = enemyList[i].frames[17 + enemyAnimFrame[i]];
        } else {
          enemyAnimType[i] = (enemyList[i].dx >= 0) ? 0 : 1;
          enemyAnimFrame[i] = 0;
          // play enemy kick sound here
          // Sound_Explosion();
        }
      }
    }
  }
}

void DrawEnemy(void) {
  for(int i = 0; i < 3; i++) {
    if(enemyList[i].life != 0) {
      // erase old position only if enemy moved
      if((enemyOldX[i] != enemyList[i].x) || (enemyOldY[i] != enemyList[i].y)) {
        ST7735_DrawBitmap(enemyOldX[i] >> FIX, enemyOldY[i] >> FIX,
                          Black, enemyList[i].size, enemyList[i].size); // erase old
      }
      ST7735_DrawBitmapTransparent(enemyList[i].x >> FIX, enemyList[i].y >> FIX,
                        enemyList[i].image, enemyList[i].size, enemyList[i].size, 0xFFFF); // draw new
      // save position for next erase
      enemyOldX[i] = enemyList[i].x;
      enemyOldY[i] = enemyList[i].y;
    }
  }
}
void Collision(void) {
   if(player.x<(0<<FIX)) {
    player.x=0<<FIX;
  } 
  if(player.x>((127-player.width)<<FIX)) {
    player.x= (127-player.width)<<FIX;
  }
   if(player.y>(159<<FIX)) {
    player.y= 159<<FIX;
  }
   if(player.y<(player.height<<FIX)) {
    player.y= player.height<<FIX;
  }
}
void PLL_Init(void){ // set phase lock loop (PLL)
  // Clock_Init40MHz(); // run this line for 40MHz
  Clock_Init80MHz(0);   // run this line for 80MHz
}
uint32_t DataX;
uint32_t DataY;
uint32_t Flag;


void OutFix(uint32_t n){
// resolution is 0.001cm
// n is integer 0 to 2000
// output to ST7735 0.000cm to 2.000cm
 // write this
 printf("d=%1u.%.3u cm",n/1000,n%1000);
}

Arabic_t ArabicAlphabet[]={
alif,ayh,baa,daad,daal,dhaa,dhaal,faa,ghayh,haa,ha,jeem,kaaf,khaa,laam,meem,noon,qaaf,raa,saad,seen,sheen,ta,thaa,twe,waaw,yaa,zaa,space,dot,null
};
Arabic_t Hello[]={alif,baa,ha,raa,meem,null}; // hello
Arabic_t WeAreHonoredByYourPresence[]={alif,noon,waaw,ta,faa,raa,sheen,null}; // we are honored by your presence
int main0(void){ // main 0, demonstrate Arabic output
  Clock_Init80MHz(0);
  LaunchPad_Init();
  ST7735_InitR(INITR_REDTAB); // INITR_REDTAB for AdaFruit, INITR_BLACKTAB for HiLetGo
  ST7735_FillScreen(ST7735_WHITE);
  Arabic_SetCursor(0,15);
  Arabic_OutString(Hello);
  Arabic_SetCursor(0,31);
  Arabic_OutString(WeAreHonoredByYourPresence);
  Arabic_SetCursor(0,63);
  Arabic_OutString(ArabicAlphabet);
  while(1){
  }
}


int mainL(void) { // light check THEY WORK
Clock_Init80MHz(0);
  LaunchPad_Init();
  LED_Init();
   while(1) {
    LED_On(Glight);
    Clock_Delay1ms(10);
    LED_Off(Glight);
    Clock_Delay1ms(10);
    LED_On(Rlight);
        Clock_Delay1ms(10);
    LED_Off(Rlight);
        Clock_Delay1ms(10);

  }
}

// games  engine runs at 30Hz
/*void TIMG12_IRQHandler(void){uint32_t pos,msg;
  if((TIMG12->CPU_INT.IIDX) == 1){ // this will acknowledge
    GPIOB->DOUTTGL31_0 = GREEN; // toggle PB27 (minimally intrusive debugging)
    GPIOB->DOUTTGL31_0 = GREEN; // toggle PB27 (minimally intrusive debugging)
// game engine goes here
    // 1) sample slide pot
    // 2) read input switches

    // 3) move sprites
    // 4) start sounds
    // 5) set semaphore
    // NO LCD OUTPUT IN INTERRUPT SERVICE ROUTINES
    GPIOB->DOUTTGL31_0 = GREEN; // toggle PB27 (minimally intrusive debugging)
  }
}
*/
uint8_t TExaS_LaunchPadLogicPB27PB26(void){
  return (0x80|((GPIOB->DOUT31_0>>26)&0x03));
}

typedef enum {English, Spanish, Portuguese, French} Language_t;
Language_t myLanguage=English;
const char Hello_English[] ="Hello";
const char Hello_Spanish[] ="\xADHola!";
const char Hello_Portuguese[] = "Ol\xA0";
const char Hello_French[] ="All\x83";
const char Goodbye_English[]="Goodbye";
const char Goodbye_Spanish[]="Adi\xA2s";
const char Goodbye_Portuguese[] = "Tchau";
const char Goodbye_French[] = "Au revoir";
const char Language_English[]="English";
const char Language_Spanish[]="Espa\xA4ol";
const char Language_Portuguese[]="Portugu\x88s";
const char Language_French[]="Fran\x87" "ais";
// Replace existing Phrases array and add new strings:
const char Win_English[] = "You Win";
const char Win_Spanish[] = "Tu ganas";
const char Lose_English[] = "You Lose";
const char Lose_Spanish[] = "Tu pierdes";

typedef enum {HELLO, GOODBYE, LANGUAGE, WIN, LOSE} phrase_t;

const char *Phrases[5][2] = {
  {Hello_English, Hello_Spanish},
  {Goodbye_English, Goodbye_Spanish},
  {Language_English, Language_Spanish},
  {Win_English, Win_Spanish},
  {Lose_English, Lose_Spanish}
};
// use main1 to observe special characters
void WaitForLanguageChoice(void) {
  uint32_t inp;
  while(1) {
    inp = Switch_In();          // use your existing Switch_In
    if(inp == 1) { myLanguage = English; break; }
    else if(inp == 2) { myLanguage = Spanish; break; }
  }
  ST7735_FillScreen(ST7735_BLACK);
}

void DrawStartScreen(void) {
  ST7735_FillScreen(ST7735_BLACK);
  ST7735_SetCursor(1, 2);
  ST7735_OutString("SELECT LANGUAGE");
  ST7735_SetCursor(0, 6);
  ST7735_OutString("Right Switch:English");
  ST7735_SetCursor(0, 8);
  ST7735_OutString("Left Switch:Spanish");
  WaitForLanguageChoice();
}

int main1(void){ // main1
    char l;
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitPrintf(INITR_REDTAB); // INITR_REDTAB for AdaFruit, INITR_BLACKTAB for HiLetGo
  ST7735_FillScreen(0x0000);            // set screen to black
  for(phrase_t myPhrase=HELLO; myPhrase<= GOODBYE; myPhrase++){
    for(Language_t myL=English; myL<= French; myL++){
         ST7735_OutString((char *)Phrases[LANGUAGE][myL]);
      ST7735_OutChar(' ');
         ST7735_OutString((char *)Phrases[myPhrase][myL]);
      ST7735_OutChar(13);
    }
  }
  Clock_Delay1ms(3000);
  ST7735_FillScreen(0x0000);       // set screen to black
  l = 128;
  while(1){
    Clock_Delay1ms(2000);
    for(int j=0; j < 3; j++){
      for(int i=0;i<16;i++){
        ST7735_SetCursor(7*j+0,i);
        ST7735_OutUDec(l);
        ST7735_OutChar(' ');
        ST7735_OutChar(' ');
        ST7735_SetCursor(7*j+4,i);
        ST7735_OutChar(l);
        l++;
      }
    }
  }
}

int main (void) { //check collision
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  Switch_Init();
  LED_Init();
  ST7735_InitPrintf(INITR_BLACKTAB); // INITR_REDTAB for AdaFruit, INITR_BLACKTAB for HiLetGo
    //note: if you colors are weird, see different options for
    // ST7735_InitR(INITR_REDTAB); inside ST7735_InitPrintf()
    DrawStartScreen();
    Sound_Init();
  ST7735_FillScreen(ST7735_BLACK);
    ADCinit(); //ADC1 channel 5, PB18, slidepot for x
  ADC0init();// ADC0 channel 8, PB20, slidepot for y  
  SpriteInit();
  EnemyInit();
  lastPress=0;
  numPunches=0;
   TimerG12_IntArm(80000000/30,2);
  NVIC->ISER[0] = 1<<12;
  // initialize all data structures
  __enable_irq();
    while(1){
  while(Flag == 0){}
  Flag = 0;
  enemyMove();
  DrawEnemy();
  Move();
  Collision();
  overlap();
  playerPunch();
  Draw();
  DrawHealth();
  if(winGame || gameOver) {
    ST7735_FillScreen(ST7735_BLACK);
    ST7735_SetCursor(2, 7);
    if(winGame) {
      ST7735_OutString((char *)Phrases[WIN][myLanguage]);
        ST7735_SetCursor(2, 8);
        if(score>100) {
          score=100;
        }
        ST7735_OutString("Score:");
      ST7735_OutUDec(score);
    }
    else {
      ST7735_OutString((char *)Phrases[LOSE][myLanguage]);
      ST7735_SetCursor(2, 8);
        ST7735_OutString("Score:");
      ST7735_OutUDec(score/4);
      while(1) {
        Sound_PlayerGrunt();
      }
    }
    while(1) {}
  }
}
}

int mainSlidePos (void) { // mainChangePos check Slidepot positions
__disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitPrintf(INITR_REDTAB); // INITR_REDTAB for AdaFruit, INITR_BLACKTAB for HiLetGo
  ST7735_FillScreen(ST7735_BLACK);
  ADCinit(); //ADC1 channel 5, PB18, slidepot for x
  ADC0init();// ADC0 channel 8, PB20, slidepot for y  
  Switch_Init(); // initialize switches
  LED_Init();    // initialize LED
  TExaS_Init(0,0,&TExaS_LaunchPadLogicPB27PB26); // PB27 and PB26
    // initialize interrupts on TimerG12 at 30 Hz
  TimerG12_IntArm(80000000/30,2);
  NVIC->ISER[0] = 1<<12;
  // initialize all data structures
  __enable_irq();
  DataX=0;
DataY=0;
   while(1){
    // wait for semaphore
        while(Flag==0){}
        if(PlayerMoveFlag==1) {
          Move();
        }

}
}

// use main2 to observe graphics
/*int main2(void){ // main2
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitPrintf(INITR_REDTAB); // INITR_REDTAB for AdaFruit, INITR_BLACKTAB for HiLetGo
    //note: if you colors are weird, see different options for
    // ST7735_InitR(INITR_REDTAB); inside ST7735_InitPrintf()
  ST7735_FillScreen(ST7735_BLACK);
  ST7735_DrawBitmap(22, 159, PlayerShip0, 18,8); // player ship bottom
  ST7735_DrawBitmap(53, 151, Bunker0, 18,5);
  ST7735_DrawBitmap(42, 159, PlayerShip1, 18,8); // player ship bottom
  ST7735_DrawBitmap(62, 159, PlayerShip2, 18,8); // player ship bottom
  ST7735_DrawBitmap(82, 159, PlayerShip3, 18,8); // player ship bottom
  ST7735_DrawBitmap(0, 9, SmallEnemy10pointA, 16,10);
  ST7735_DrawBitmap(20,9, SmallEnemy10pointB, 16,10);
  ST7735_DrawBitmap(40, 9, SmallEnemy20pointA, 16,10);
  ST7735_DrawBitmap(60, 9, SmallEnemy20pointB, 16,10);
  ST7735_DrawBitmap(80, 9, SmallEnemy30pointA, 16,10);

  for(uint32_t t=500;t>0;t=t-5){
    SmallFont_OutVertical(t,104,6); // top left
    Clock_Delay1ms(50);              // delay 50 msec
  }
  ST7735_FillScreen(0x0000);   // set screen to black
  ST7735_SetCursor(1, 1);
  ST7735_OutString("GAME OVER");
  ST7735_SetCursor(1, 2);
  ST7735_OutString("Nice try,");
  ST7735_SetCursor(1, 3);
  ST7735_OutString("Earthling!");
  ST7735_SetCursor(2, 4);
  ST7735_OutUDec(1234);
  while(1){
  }
}
*/

// use main3 to test switches and LEDs
int main3(void){ // main3
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  Switch_Init(); // initialize switches
  LED_Init(); // initialize LED
  while(1){
    // write code to test switches and LEDs
    while(Switch_In()==0) {}
    if(Switch_In()==2) {
    LED_On(Glight);
    Clock_Delay1ms(10);
    LED_Off(Glight);
    Clock_Delay1ms(10); 
    }
    else if(Switch_In()==1) {
    LED_On(Rlight);
    Clock_Delay1ms(10);
    LED_Off(Rlight);
    Clock_Delay1ms(10); 
    }
    }
  }

// use main4 to test sound outputs
 int main4(void){ uint32_t last=0,now;
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  Switch_Init(); // initialize switches
  LED_Init(); // initialize LED
  Sound_Init();  // initialize sound
  TExaS_Init(ADC0,6,0); // ADC1 channel 6 is PB20, TExaS scope
  __enable_irq();
  while(1){
    now = Switch_In(); // one of your buttons
    if((last == 0)&&(now == 1)){
      Sound_Shoot(); // call one of your sounds
    }
    if((last == 0)&&(now == 2)){
      Sound_Killed(); // call one of your sounds
    }
    if((last == 0)&&(now == 4)){
      Sound_Explosion(); // call one of your sounds
    }
    if((last == 0)&&(now == 8)){
      Sound_Fastinvader1(); // call one of your sounds
    }
    // modify this to test all your sounds
  }
}

// ALL ST7735 OUTPUT MUST OCCUR IN MAIN
uint32_t Position;
  uint32_t Time;
  int mainP(void){ // test SlidePotconnections
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitPrintf(INITR_REDTAB); // INITR_REDTAB for AdaFruit, INITR_BLACKTAB for HiLetGo
  ST7735_FillScreen(ST7735_BLACK);
  ADCinit(); //ADC1 channel 5, PB18, slidepot for x
  ADC0init();// ADC0 channel 8, PB20, slidepot for y  
  Switch_Init(); // initialize switches
  LED_Init();    // initialize LED
  Sound_Init();  // initialize sound
  TExaS_Init(0,0,&TExaS_LaunchPadLogicPB27PB26); // PB27 and PB26
    // initialize interrupts on TimerG12 at 30 Hz
  TimerG12_IntArm(80000000/30,2);
  NVIC->ISER[0] = 1<<12;
  // initialize all data structures
  __enable_irq();
Time=0;

  while(1){
    // wait for semaphore
        while(Flag==0){}
Flag=0;
       // clear semaphore
       // update ST7735R
            Position=Convert(DataX);
          // move cursor to top
    // display distance in top row OutFix
    ST7735_SetCursor(0, 0);
    OutFix(Position);
    if((Time%15)==0){
      ST7735_PlotPoint(Position);
      ST7735_PlotNextErase(); // data plotted at about 2 Hz

    // check for end game or level switch
}
  }
  }

int main5(void){ // final main
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitPrintf(INITR_REDTAB); // INITR_REDTAB for AdaFruit, INITR_BLACKTAB for HiLetGo
  ST7735_FillScreen(ST7735_BLACK);
  ADCinit(); //ADC1 channel 5, PB18, slidepot for x
  ADC0init();// ADC0 channel 8, PB20, slidepot for y  
  Switch_Init(); // initialize switches
  LED_Init();    // initialize LED
  Sound_Init();  // initialize sound
  TExaS_Init(0,0,&TExaS_LaunchPadLogicPB27PB26); // PB27 and PB26
    // initialize interrupts on TimerG12 at 30 Hz
  TimerG12_IntArm(80000000/30,2);
  NVIC->ISER[0] = 1<<12;
  // initialize all data structures
  __enable_irq();
Time=0;
  while(1){
    // wait for semaphore
        while(Flag==0){}
Flag=0;
       // clear semaphore
       // update ST7735R
            Position=Convert(DataX);
          // move cursor to top
    // display distance in top row OutFix
    ST7735_SetCursor(0, 0);
    OutFix(Position);
    if((Time%15)==0){
      ST7735_PlotPoint(Position);
      ST7735_PlotNextErase(); // data plotted at about 2 Hz

    // check for end game or level switch
}
  }
  }


uint32_t xData;
uint32_t yData;



void TIMG12_IRQHandler(void){
  if((TIMG12->CPU_INT.IIDX) == 1){
    Time++;

    // sample 12-bit ADC0 channel 5, slidepot
    // In your ISR, average 8 samples
    // store data into mailbox
    // set the semaphore
    uint32_t xSum = 0;
    uint32_t ySum = 0;
    for(int i = 0; i < 8; i++){
      xSum += ADCin();
      ySum += ADC0in();
    }

    enemyMoveFlag = 1;

    buttonPress = Switch_In();
    if(buttonPress == 1 && lastPress == 0){
      playerPunchFlag = 1;
      lastPress = buttonPress;
    }
    else if((buttonPress == 2 && lastPress == 0) && numPunches >= 10){
      specialPunchFlag = 1;
      lastPress = buttonPress;
    }

    xData = xSum / 8;
    yData = ySum / 8;
    ConvertedDataX = ((xData * 127) / 4095) << FIX;
    ConvertedDataY = ((yData * 159) / 4095) << FIX;
    if((ConvertedDataX >> FIX) != (player.x >> FIX) ||
       (ConvertedDataY >> FIX) != (player.y >> FIX)){
      PlayerMoveFlag = 1;
    }

    // advance PLAYER animation every ANIMSPEED ticks
    if(animating){
      animTimer++;
      if(animTimer >= ANIMSPEED){
        animTimer = 0;
        animFrame++;
      }
    }

    // advance each ENEMY animation every ANIMSPEED ticks
    for(int i = 0; i < 4; i++){
      if(enemyAnimating[i]){
        enemyAnimTimer[i]++;
        if(enemyAnimTimer[i] >= ANIMSPEED){
          enemyAnimTimer[i] = 0;
          enemyAnimFrame[i]++;
        }
      }
    }

    Flag = 1;
  }
}