#include <stdint.h>
#include <stm32f411xe.h>
#include "uart.h"

#define USART1EN            (1U << 4)
#define GPIOAEN             (1U << 0)
#define TX_EN               (1U << 3)
#define RX_EN               (1U << 2)
#define USART_EN            (1U << 13)
#define SR_TXE              (1U << 7)
#define SR_RXNE             (1U << 5)

#define UART1TX_PIN         9
#define UART1RX_PIN         10

#define PERIPH_CLK          16000000
#define BAUDRATE            115200


//Global variable declaration
volatile char buffer[BufferSize];
volatile uint8_t head = 0;
volatile uint8_t tail = 0;

//Function Prototypes
static uint16_t compute_Baudrate(uint32_t periph_clk , uint32_t baudrate);
void transmit_data(int data);
void uart_init(void);
void buffer_write(char data);
char buffer_read(void);

//Function Definitions
void uart_init(void){
    //Enable clock
    RCC -> APB2ENR |= USART1EN ;
    RCC -> AHB1ENR |= GPIOAEN ;

    //GPIO Setup for TX pin
    GPIOA -> MODER &= ~(1U << (UART1TX_PIN * 2));
    GPIOA -> MODER |= (2U << (UART1TX_PIN * 2));
    GPIOA -> AFR[1] |= (7U << 4);

    //GPIO Setup for RX pin
    GPIOA -> MODER &= ~(1U << (UART1RX_PIN * 2));
    GPIOA -> MODER |= (2U << (UART1RX_PIN * 2));
    GPIOA -> AFR[1] |= (7U << 8);

    //UART Configuration
    USART1 -> BRR = compute_Baudrate(PERIPH_CLK , BAUDRATE);
    USART1 -> CR1 |= TX_EN;
    USART1 -> CR1 |= RX_EN;
    USART1 -> CR1 |= USART_EN;

    //Interrupt Setup
    USART1 -> CR1 |= SR_RXNE;
    NVIC_EnableIRQ(USART1_IRQn);
}

static uint16_t compute_Baudrate(uint32_t periph_clk , uint32_t baudrate){
    return ((periph_clk + (baudrate/2))/baudrate);
}

void transmit_data(int data){
    while(!(USART1 -> SR & SR_TXE)){

    }
    USART1 -> DR = (data & 0xff);

}

void USART1_IRQHandler(void){
    if(USART1 -> SR & SR_RXNE){
        buffer_write((char)(USART1 -> DR & 0xff));
    }
}

void buffer_write(char data){
    buffer[head] = data;
    head = (head + 1 ) % BufferSize;
}

char buffer_read(void){
    if(head == tail){
        return '\0';
    }
    char data_to_return = buffer[tail];
    tail = (tail + 1 ) % BufferSize;
    return data_to_return;
}