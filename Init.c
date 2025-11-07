#include "MKL46Z4.h"                    // NXP::Device:Startup

uint32_t volatile msticks = 0;
void InitLED()
{
		SIM->SCGC5 |= SIM_SCGC5_PORTD_MASK; // Enable clock for Port D
		PORTD->PCR[5] = PORT_PCR_MUX(1); // Select GPIO for PORTD5
		PTD->PDDR |= (1 << 5); // configure PTD5 output
		SIM->SCGC5 |= SIM_SCGC5_PORTE_MASK;  // Enable clock cho Port E (khác Port D!)
		PORTE->PCR[29] = PORT_PCR_MUX(1);    // Select GPIO for PTE29
		PTE->PDDR |= (1 << 29); 
}

void InitSwitch(void)
{
    SIM->SCGC5 |= SIM_SCGC5_PORTC_MASK;
    PORTC->PCR[3] = PORT_PCR_MUX(1) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;   // SW1
    PORTC->PCR[12] = PORT_PCR_MUX(1) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;  // SW3
    PTC->PDDR &= ~(1u << 3);		//Input SW1
		PTC->PDDR &= ~(1u << 12);  // Input SW3
}

void InitSysTick(void)
{
    SysTick->LOAD = SystemCoreClock / 1000;   //timer counts to 0 in 1ms
    SysTick->CTRL = 7;     // Enable + interrupt
}

void SysTick_Handler(void) 
{
		msticks++;
}

void Delay(uint32_t time)
{
	  uint32_t start = msticks;
    while ((msticks - start) < time);
}

void SeatBeltSystem(void)
{
    int seat = !(PTC->PDIR & (1u << 3));   // SW1 (Seat) 
    int belt = !(PTC->PDIR & (1u << 12));  // SW3 (Belt) 
    static uint32_t seat_start = 0;        // count time
		static int last_belt = 0; 
		
		// reset time when belt changes
		if (belt != last_belt) {
        seat_start = msticks; 
        last_belt = belt;
    }

    if (!seat)
    {
        // no seat
        PTD->PSOR = (1u << 5);  
        PTE->PSOR = (1u << 29);   
        seat_start = 0;           
    }
    else if (seat && !belt)
    {
        // seated and no belt
        if (seat_start == 0)
        {
            seat_start = msticks;  // time on
        }

        if ((msticks - seat_start) < 3000)
        {
            // no belt < 3 second
            PTE->PSOR = (1u << 29);  // Red led toggle
						PTD->PSOR = (1u << 5);  // Green led off
						Delay(500);   
        }
        else
        {
            //  no belt > 30 second
            PTE->PTOR = (1u << 29); // Red led on
            Delay(500);  
        }
    }
    else if (seat && belt)
    {
        // belt
        PTE->PSOR = (1u << 29);   // Red Led off
        PTD->PCOR = (1u << 5);    // Green Led on
    }
}
