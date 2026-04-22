#include <stdint.h>

#define RCC_AHB1ENR (0x40023830)
#define GPIOC_MODER (0x40020800)
#define GPIOC_ODR   (0x40020814)

int main(void){
    //define pointers for the addresses

    volatile uint32_t *pRCC_AHB1ENR = (volatile uint32_t *)RCC_AHB1ENR;
    volatile uint32_t *pGPIOC_MODER = (volatile uint32_t *)GPIOC_MODER;
    volatile uint32_t *pGPIOC_ODR = (volatile uint32_t *)GPIOC_ODR;

    //enable clock for the peripheral
    *pRCC_AHB1ENR |= (1<<2);

    //set output mode 
    *pGPIOC_MODER &= ~(3<<26);
    *pGPIOC_MODER |= (1<<26);

    while(1){
        *pGPIOC_ODR |= (1<<13);
        for(uint32_t i = 0 ; i < 4000000 ; i++);
        *pGPIOC_ODR &= ~(1<<13);
        for(uint32_t i = 0 ; i < 4000000 ; i++);
    }
}