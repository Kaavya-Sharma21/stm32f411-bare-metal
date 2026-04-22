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
#define pNVIC_ISER0     ((volatile uint32_t *)(0xE000E100)) 
#define pTIM2_DIER      ((volatile uint32_t *)(0x40000000 + 0x0C)) 

void TIM2_IRQHandler(void);

int main(void){
    //Enable Clock
    *pRCC_APB1ENR |= (1<<0);
    *pRCC_AHB1ENR |= (1<<2);

    //GPIO Setup
    *pGPIOC_MODER &= ~(3<<26);
    *pGPIOC_MODER |= (1<<26);

     //Setting up the prescaler
    *pTIM2_PSC = 15999;

    //Setting up the ARR
    *pTIM2_ARR = 200;

    //Resetting the COunter
    *pTIM2_CNT = 0;

    //Enable the interrupt
    *pTIM2_DIER |= (1<<0);
    *pNVIC_ISER0 |= (1<<28);
    
    //Enable the counter
    *pTIM2_CR1 |= (1<<0);

    while(1){
        //do useful work
    }
}

void TIM2_IRQHandler(void){
    //Clear the flag
    *pTIM2_SR &= ~(1<<0);
    
    //Toggle the LED
    *pGPIOC_ODR ^= (1<<13);
}