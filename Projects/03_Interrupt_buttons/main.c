#include <stdint.h>

#define RCC_AHB1ENR     (0x40023830)
#define RCC_APB2ENR     (0x40023844)
#define GPIOC           (0x40020800)
#define GPIOA           (0x40020000)
#define GPIOC_MODER     (0x40020800)
#define GPIOA_MODER     (0x40020000)
#define GPIOA_PUPD      (0x4002000C)
#define GPIOC_ODR       (0x40020814)
#define SYSCFG_EXTICR1  (0x40013808)
#define EXTI_IMR        (0x40013C00)
#define EXTI_FTSR       (0x40013C0C)
#define NVIC_ISER0      (0xE000E100)
#define EXTI_PR         (0x40013C14)

volatile uint32_t led_state = 0;

void EXTI0_IRQHandler(void);

int main(void){
    //Define pointers
    volatile uint32_t *pRCC_AHB1ENR = (volatile uint32_t *)RCC_AHB1ENR;
    volatile uint32_t *pRCC_APB2ENR = (volatile uint32_t *)RCC_APB2ENR;
    volatile uint32_t *pGPIOC = (volatile uint32_t *)GPIOC;
    volatile uint32_t *pGPIOA = (volatile uint32_t *)GPIOA;
    volatile uint32_t *pGPIOC_MODER = (volatile uint32_t *)GPIOC_MODER;
    volatile uint32_t *pGPIOA_MODER = (volatile uint32_t *)GPIOA_MODER;
    volatile uint32_t *pGPIOA_PUPD = (volatile uint32_t *)GPIOA_PUPD;
    volatile uint32_t *pGPIOC_ODR = (volatile uint32_t *)GPIOC_ODR;
    volatile uint32_t *pSYSCFG_EXTICR1 = (volatile uint32_t *)SYSCFG_EXTICR1;
    volatile uint32_t *pEXTI_IMR = (volatile uint32_t *)EXTI_IMR; 
    volatile uint32_t *pEXTI_FTSR = (volatile uint32_t *)EXTI_FTSR; 
    volatile uint32_t *pEXTI_PR = (volatile uint32_t *)EXTI_PR; 
    volatile uint32_t *pNVIC_ISER0 = (volatile uint32_t *)NVIC_ISER0; 

    __asm volatile ("cpsie i");
    
    //Enable Clock
    *pRCC_AHB1ENR |= (5<<0);
    *pRCC_APB2ENR |= (1<<14);

    //GPIO Setup
    *pGPIOC_MODER &= ~(3<<26);
    *pGPIOC_MODER |= (1<<26);
    *pGPIOA_MODER &= ~(3<<0);
    *pGPIOA_PUPD &= ~(3<<0);
    *pGPIOA_PUPD |= (1<<0);

    //GPIO MODE Setup 
    *pGPIOC_ODR |= (1<<13);

    //Configure syscfg for PA0
    *pSYSCFG_EXTICR1 &= ~(0xF << 0);

    *pEXTI_PR |= (1<<0);

    //Setting NVIC
    *pNVIC_ISER0 |= (1<<6);

    //Setting up the interrupt 
    *pEXTI_IMR |= (1<<0);
    *pEXTI_FTSR |= (1<<0);

    while(1){
        //Do nothing here
    }
}

void EXTI0_IRQHandler(void){
    volatile uint32_t *pEXTI_PR = (volatile uint32_t *)EXTI_PR;
    volatile uint32_t *pGPIOC_ODR = (volatile uint32_t *)GPIOC_ODR;

    for(volatile int i = 0; i < 500000; i++);

    *pEXTI_PR |= (1<<0);
    *pGPIOC_ODR ^= (1<<13);

}
