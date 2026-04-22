#include <stdint.h>

#define pRCC_APB1ENR    ((volatile uint32_t *)(0x40023800 + 0x40))
#define pRCC_AHB1ENR    ((volatile uint32_t *)(0x40023800 + 0x30)) 
#define pTIM2_CR1       ((volatile uint32_t *)(0x40000000)) 
#define pTIM2_SR        ((volatile uint32_t *)(0x40000000 + 0x10)) 
#define pTIM2_PSC       ((volatile uint32_t *)(0x40000000 + 0x28)) 
#define pTIM2_ARR       ((volatile uint32_t *)(0x40000000 + 0x2C)) 
#define pTIM2_CNT       ((volatile uint32_t *)(0x40000000 + 0x24)) 
#define pGPIOC_MODER    ((volatile uint32_t *)(0x40020800)) 
#define pGPIOC_ODR      ((volatile uint32_t *)(0x40020814)) 

void delay_ms(uint32_t ms);

int main(void){
    //Enable Clock
    *pRCC_APB1ENR |= (1<<0);
    *pRCC_AHB1ENR |= (1<<2);

    //GPIO Setup
    *pGPIOC_MODER &= ~(3<<26);
    *pGPIOC_MODER |= (1<<26);

    while(1){
        *pGPIOC_ODR ^= (1<<13);

        delay_ms(500);
    }
}

void delay_ms(uint32_t ms){
    //Setting up the prescaler
    *pTIM2_PSC = 15999;

    //Setting up the ARR
    *pTIM2_ARR = ms;

    //Resetting the COunter
    *pTIM2_CNT = 0;

    //Enable the counter
    *pTIM2_CR1 |= (1<<0);

    //Wait for the Interrupt flag
    while(!(*pTIM2_SR & (1<<0)));

    //Cleanup
    *pTIM2_SR &= ~(1<<0);
    *pTIM2_CR1 &= ~(1<<0);
}