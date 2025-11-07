#include "MKL46Z4.h"
#include "init.h"

int main(void)
{
    InitLED();
    InitSwitch();
    InitSysTick();

    while (1)
    {
        SeatBeltSystem();
    }
}
