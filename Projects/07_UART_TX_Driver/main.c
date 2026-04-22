#include <stdint.h>
#include <stm32f411xe.h>

#define USART1EN            (1U << 4)
#define GPIOAEN             (1U << 0)
#define TX_EN               (1U << 3)
#define USART_EN            (1U << 13)
#define SR_TXE              (1U << 7)

#define UART1TX_PIN         9
#define UART1RX_PIN         10

#define PERIPH_CLK          16000000
#define BAUDRATE            115200

static uint16_t compute_Baudrate(uint32_t periph_clk , uint32_t baudrate);
static void transmit_data(int data);

int main(void){
    //Enable clock
    RCC -> APB2ENR |= USART1EN ;
    RCC -> AHB1ENR |= GPIOAEN ;

    //GPIO Setup
    GPIOA -> MODER &= ~(3U << (UART1TX_PIN * 2));
    GPIOA -> MODER |= (2U << (UART1TX_PIN * 2));
    GPIOA -> AFR[1] |= (7U << 4);

    //UART Configuration
    USART1 -> BRR = compute_Baudrate(PERIPH_CLK , BAUDRATE);
    USART1 -> CR1 |= TX_EN;
    USART1 -> CR1 |= USART_EN;

    while(1){
        transmit_data('F');
    }
}

static uint16_t compute_Baudrate(uint32_t periph_clk , uint32_t baudrate){
    return ((periph_clk + (baudrate/2))/baudrate);
}

static void transmit_data(int data){
    while(!(USART1 -> SR & SR_TXE)){

    }
    USART1 -> DR = data;

}
