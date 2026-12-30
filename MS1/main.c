#include "stm32f4xx.h"

void delay_ms(uint32_t ms)
{
    for (volatile uint32_t i = 0;
         i < ms * 1600U; i++)
    {
        __NOP();
    }
}

int main(void)
{
    // Enable GPIOC clock (bit 2)
    RCC->AHB1ENR |= (1U << 2);

    // Configure PC13 as output (bits 27:26 = 01)
    GPIOC->MODER &= ~(3U << 26);
    GPIOC->MODER |= (1U << 26);

    // Configure PC13 as push-pull
    GPIOC->OTYPER &= ~(1U << 13);

    // No pull-up or pull-down
    GPIOC->PUPDR &= ~(3U << 26);

    while (1)
    {
        // LED ON: reset PC13 to LOW
        GPIOC->BSRR = (1U << 29);
        delay_ms(500);

        // LED OFF: set PC13 to HIGH
        GPIOC->BSRR = (1U << 13);
        delay_ms(500);
    }
}
