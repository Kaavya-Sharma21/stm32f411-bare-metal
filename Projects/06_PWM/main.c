#include <stdint.h>

#define pRCC_AHB1ENR    ((volatile uint32_t *)(0x40023800 + 0X30 ))
#define pRCC_APB1ENR    ((volatile uint32_t *)(0x40023800 + 0x40))
#define pTIM2_PSC       ((volatile uint32_t *)(0x40000000 + 0x28))
#define pTIM2_ARR       ((volatile uint32_t *)(0x40000000 + 0x2C))
#define pTIM2_CR1       ((volatile uint32_t *)(0x40000000))
#define pTIM2_SR        ((volatile uint32_t *)(0x40000000  + 0x10))
#define pTIM2_DIER      ((volatile uint32_t *)(0x40000000 + 0x0C))
#define pTIM2_CCMR1     ((volatile uint32_t *)(0x40000000 + 0x18))
#define pTIM2_CCER      ((volatile uint32_t *)(0x40000000 + 0x20))
#define pTIM2_CCR1      ((volatile uint32_t *)(0x40000000 + 0x34))
#define pGPIOA_MODER    ((volatile uint32_t *)(0x40020000))
#define pGPIOA_AFRL     ((volatile uint32_t *)(0x40020000 + 0x20)) 
#define pNVIC_ISER0     ((volatile uint32_t *)(0xE000E100)) 

#define PRESCALER   (15)
#define ARR         (1000)

void TIM2_IRQHandler(void);

int main(void){
    //Enable clock
    *pRCC_AHB1ENR |= (1<<0);
    *pRCC_APB1ENR |= (1<<0);

    //GPIO Setup
    *pGPIOA_MODER &= ~(3<<0);
    *pGPIOA_MODER |= (2<<0);
    *pGPIOA_AFRL |= (0x01<<0);

    //Configure timer
    *pTIM2_PSC = PRESCALER;
    *pTIM2_ARR = ARR;

    //Configure PWM Mode
    *pTIM2_CR1 |= (1<<0);
    *pTIM2_CCMR1 &= ~(0xFF);    //Cleared CH1
    *pTIM2_CCMR1 |= (6<<4);     //PWM1 Mode selected
    *pTIM2_CCMR1 |= (1<<3);     //PreLoad enable
    *pTIM2_CCER |= (1<<0);      //Output enabled

    //Enable interrupt
    *pTIM2_DIER |= (1<<0);
    *pNVIC_ISER0 |= (1<<28);

    while(1){
        //do useful work
    }
}

void TIM2_IRQHandler(void){
    *pTIM2_SR &= ~(1<<0);   //Clear the flag

    static uint32_t brightness = 0;
    static int32_t direction = 1;      //1 = Fading up , -1 = Fading down

    brightness += direction;

    if(brightness >= ARR){
        brightness = ARR;
        direction = -1;
    }else if(brightness <=0){
        brightness = 0;
        direction = 1;
    }

    *pTIM2_CCR1 = brightness;
}