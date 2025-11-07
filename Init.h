#include "MKL46Z4.h"

extern volatile uint32_t msticks;

void InitLED(void);
void InitSwitch(void);
void InitSysTick(void);
void Delay(uint32_t time);
void SeatBeltSystem(void);