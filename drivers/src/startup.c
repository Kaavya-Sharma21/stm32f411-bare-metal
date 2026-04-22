#include <stdint.h>

/* Linker script symbols */
extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

/* Function prototypes */
void Reset_Handler(void);
void Default_Handler(void);

/* Cortex-M4 core handlers */
void NMI_Handler(void)              __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)              __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)           __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)          __attribute__((weak, alias("Default_Handler")));

/* STM32F411 Peripheral Interrupt Handlers */
void WWDG_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void)    __attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream0_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream1_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream4_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream5_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream6_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
// Note: EXTI9_5 is further down, there are reserved spots here

void EXTI9_5_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_TIM9_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream7_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void SDIO_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream1_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream2_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream3_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream4_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void OTG_FS_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream5_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream6_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream7_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void USART6_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void I2C3_EV_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C3_ER_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void FPU_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void SPI4_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void SPI5_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));

/* Vector Table */
__attribute__((section(".isr_vector")))
uint32_t vector_table[] =
{
    (uint32_t)&_estack,
    (uint32_t)Reset_Handler,
    (uint32_t)NMI_Handler,
    (uint32_t)HardFault_Handler,
    (uint32_t)MemManage_Handler,
    (uint32_t)BusFault_Handler,
    (uint32_t)UsageFault_Handler,
    0, 0, 0, 0,                      // Reserved (Core)
    (uint32_t)SVC_Handler,
    (uint32_t)DebugMon_Handler,
    0,                               // Reserved
    (uint32_t)PendSV_Handler,
    (uint32_t)SysTick_Handler,

    /* External Interrupts (STM32 Specific) */
    (uint32_t)WWDG_IRQHandler,         // 0
    (uint32_t)PVD_IRQHandler,          // 1
    (uint32_t)TAMP_STAMP_IRQHandler,   // 2
    (uint32_t)RTC_WKUP_IRQHandler,     // 3
    (uint32_t)FLASH_IRQHandler,        // 4
    (uint32_t)RCC_IRQHandler,          // 5
    (uint32_t)EXTI0_IRQHandler,        // 6
    (uint32_t)EXTI1_IRQHandler,        // 7
    (uint32_t)EXTI2_IRQHandler,        // 8
    (uint32_t)EXTI3_IRQHandler,        // 9
    (uint32_t)EXTI4_IRQHandler,        // 10
    (uint32_t)DMA1_Stream0_IRQHandler, // 11
    (uint32_t)DMA1_Stream1_IRQHandler, // 12
    (uint32_t)DMA1_Stream2_IRQHandler, // 13
    (uint32_t)DMA1_Stream3_IRQHandler, // 14
    (uint32_t)DMA1_Stream4_IRQHandler, // 15
    (uint32_t)DMA1_Stream5_IRQHandler, // 16
    (uint32_t)DMA1_Stream6_IRQHandler, // 17
    (uint32_t)ADC_IRQHandler,          // 18
    
    // --- THIS IS WHERE THE BUG WAS ---
    // Positions 19, 20, 21, 22 are RESERVED. 
    // You MUST put 0 here, or TIM2 shifts up and breaks.
    0,                                 // 19 (CAN1_TX)
    0,                                 // 20 (CAN1_RX0)
    0,                                 // 21 (CAN1_RX1)
    0,                                 // 22 (CAN1_SCE)
    
    (uint32_t)EXTI9_5_IRQHandler,      // 23
    (uint32_t)TIM1_BRK_TIM9_IRQHandler,// 24
    (uint32_t)TIM1_UP_TIM10_IRQHandler,// 25
    (uint32_t)TIM1_TRG_COM_TIM11_IRQHandler,// 26
    (uint32_t)TIM1_CC_IRQHandler,      // 27
    (uint32_t)TIM2_IRQHandler,         // 28 <-- TARGET
    (uint32_t)TIM3_IRQHandler,         // 29
    (uint32_t)TIM4_IRQHandler,         // 30
    (uint32_t)I2C1_EV_IRQHandler,      // 31
    (uint32_t)I2C1_ER_IRQHandler,      // 32
    (uint32_t)I2C2_EV_IRQHandler,      // 33
    (uint32_t)I2C2_ER_IRQHandler,      // 34
    (uint32_t)SPI1_IRQHandler,         // 35
    (uint32_t)SPI2_IRQHandler,         // 36
    (uint32_t)USART1_IRQHandler,       // 37
    (uint32_t)USART2_IRQHandler,       // 38
    0,                                 // 39 (Reserved)
    (uint32_t)EXTI15_10_IRQHandler,    // 40
    (uint32_t)RTC_Alarm_IRQHandler,    // 41
    (uint32_t)OTG_FS_WKUP_IRQHandler,  // 42
    0,                                 // 43 (Reserved)
    0,                                 // 44 (Reserved)
    0,                                 // 45 (Reserved)
    0,                                 // 46 (Reserved)
    (uint32_t)DMA1_Stream7_IRQHandler, // 47
    0,                                 // 48 (FSMC)
    (uint32_t)SDIO_IRQHandler,         // 49
    (uint32_t)TIM5_IRQHandler,         // 50
    (uint32_t)SPI3_IRQHandler,         // 51
    0,                                 // 52 (UART4)
    0,                                 // 53 (UART5)
    0,                                 // 54 (TIM6)
    0,                                 // 55 (TIM7)
    (uint32_t)DMA2_Stream0_IRQHandler, // 56
    (uint32_t)DMA2_Stream1_IRQHandler, // 57
    (uint32_t)DMA2_Stream2_IRQHandler, // 58
    (uint32_t)DMA2_Stream3_IRQHandler, // 59
    (uint32_t)DMA2_Stream4_IRQHandler, // 60
    0,                                 // 61 (ETH)
    0,                                 // 62 (ETH_WKUP)
    0,                                 // 63 (CAN2_TX)
    0,                                 // 64 (CAN2_RX0)
    0,                                 // 65 (CAN2_RX1)
    0,                                 // 66 (CAN2_SCE)
    (uint32_t)OTG_FS_IRQHandler,       // 67
    (uint32_t)DMA2_Stream5_IRQHandler, // 68
    (uint32_t)DMA2_Stream6_IRQHandler, // 69
    (uint32_t)DMA2_Stream7_IRQHandler, // 70
    (uint32_t)USART6_IRQHandler,       // 71
    (uint32_t)I2C3_EV_IRQHandler,      // 72
    (uint32_t)I2C3_ER_IRQHandler,      // 73
    0,                                 // 74 (OTG_HS_EP1_OUT)
    0,                                 // 75 (OTG_HS_EP1_IN)
    0,                                 // 76 (OTG_HS_WKUP)
    0,                                 // 77 (OTG_HS)
    0,                                 // 78 (DCMI)
    0,                                 // 79 (CRYP)
    0,                                 // 80 (HASH_RNG)
    (uint32_t)FPU_IRQHandler,          // 81
    0,                                 // 82 (UART7)
    0,                                 // 83 (UART8)
    (uint32_t)SPI4_IRQHandler,         // 84
    (uint32_t)SPI5_IRQHandler,         // 85
};

/* Reset Handler */
void Reset_Handler(void)
{
    /* 1. Initialize Stack Pointer (handled by hardware on Cortex-M) */
    
    /* 2. Copy .data from FLASH to RAM */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* 3. Zero initialize .bss */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    /* --- CMSIS SPECIFIC ADDITION --- */
    extern void SystemInit(void);
    SystemInit(); 
    /* ------------------------------- */

    /* 4. Call main */
    extern int main(void);
    main();

    /* If main returns */
    while (1);
}

/* Default Handler */
void Default_Handler(void)
{
    while (1);
}