#include <stdint.h>

#define RCC_AHB1ENR (0x40023830)
#define GPIOC_MODER (0x40020800)
#define GPIOA_MODER (0x40020000)
#define GPIOA_PUPD  (0x4002000C)
#define GPIOC_ODR   (0x40020814)
#define GPIOA_IDR   (0x40020010)

int main(void){
    //define pointers
    volatile uint32_t *pRCC_AHB1ENR = (volatile uint32_t *)RCC_AHB1ENR;
    volatile uint32_t *pGPIOC_MODER = (volatile uint32_t *)GPIOC_MODER;
    volatile uint32_t *pGPIOA_MODER = (volatile uint32_t *)GPIOA_MODER;
    volatile uint32_t *pGPIOA_PUPD = (volatile uint32_t *)GPIOA_PUPD;
    volatile uint32_t *pGPIOC_ODR = (volatile uint32_t *)GPIOC_ODR;
    volatile uint32_t *pGPIOA_IDR = (volatile uint32_t *)GPIOA_IDR;

    //ennable clock
    *pRCC_AHB1ENR |= (5<<0);

    //GPIO Setup
    *pGPIOA_MODER &= ~(3<<0);
    *pGPIOC_MODER &= ~(3<<26);
    *pGPIOC_MODER |= (1<<26);

    //Set pullup resistor
    *pGPIOA_PUPD &= ~(3<<0);
    *pGPIOA_PUPD |= (1<<0);

    while(1){
        if((*pGPIOA_IDR & (1<<0))){
            *pGPIOC_ODR |= (1<<13);
        } else {
            *pGPIOC_ODR &= ~(1<<13);
        }
    }
}