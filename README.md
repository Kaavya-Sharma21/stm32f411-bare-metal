# STM32F411 Bare-Metal Programming

> Register-level embedded systems programming on the STM32F411 (Black Pill) — no HAL, no abstractions, just pure C and direct hardware control.

---

## Overview

This repository documents my journey learning bare-metal embedded programming from the ground up. Every project directly manipulates hardware registers using volatile pointers — no STM32 HAL, no Arduino libraries. The goal is to build a deep, first-principles understanding of how microcontrollers actually work.

**Target Hardware:** STM32F411CEU6 — "Black Pill" development board  
**Architecture:** ARM Cortex-M4 (512 KB Flash, 128 KB SRAM)  
**Toolchain:** ARM Embedded GCC via STM32CubeCLT  
**Build System:** GNU Make (centralized `rules.mk`)

---

## Project Progression

Each project isolates one concept and builds on the previous one.

| # | Project | Concept | Key Registers |
|---|---------|---------|---------------|
| 01 | [Blinky — Delay Loop](Projects/01_Blinky_delay/) | GPIO output, busy-wait timing | `GPIOC_MODER`, `GPIOC_ODR`, `RCC_AHB1ENR` |
| 02 | [Blinky — Button](Projects/02_Blinky_button/) | GPIO input, polling | `GPIOA_IDR`, `GPIOC_ODR` |
| 03 | [Interrupt Buttons](Projects/03_Interrupt_buttons/) | EXTI, NVIC, ISR basics | `EXTI_IMR`, `SYSCFG_EXTICR`, `NVIC_ISER` |
| 04 | [Timers — Blocking](Projects/04_Timers_blockingLoop/) | Hardware timers, polling | `TIM2_PSC`, `TIM2_ARR`, `TIM2_SR` |
| 05 | [Timers — Interrupt](Projects/05_Timers_Interrupts/) | Timer interrupts, non-blocking | `TIM2_DIER`, `TIM2_CR1`, NVIC |
| 06 | [PWM](Projects/06_PWM/) | PWM signal generation, duty cycle control | `TIMx_CCMR`, `TIMx_CCR`, `TIMx_CCER` |
| 07 | [UART TX Driver](Projects/07_UART_TX_Driver/) | Serial transmission, UART framing | `USART_BRR`, `USART_CR1`, `USART_DR` |
| 08 | [UART TX — Modular](Projects/08_UART_TX_Driver_Modular/) | Driver architecture, header/source split | `uart.h` / `uart.c` |
| 09 | [UART RX — Modular](Projects/09_UART_RX_Driver_Modular/) | Serial reception, bidirectional comms | `USART_SR`, `USART_DR` |
| 10 | [UART — Interrupt](Projects/10_UART_Driver_Interrupt/) | Interrupt-driven UART, non-blocking I/O | `USART_CR1 RXNEIE`, NVIC |
| 11 | [UART Ring Buffer](Projects/11_UART_Ring_Buffer/) | Circular buffer, producer-consumer | Custom ring buffer implementation |
| 12 | [SPI Driver](Projects/12_SPI_Driver/) | SPI protocol, master mode | `SPI_CR1`, `SPI_CR2`, `SPI_DR` |

---

## Repository Structure

```
.
├── drivers/                  # Shared low-level drivers & CMSIS headers
│   ├── inc/                  # ARM CMSIS + STM32F411 device headers
│   │   ├── core_cm4.h        # Cortex-M4 core definitions
│   │   ├── stm32f411xe.h     # Device-specific register map
│   │   └── ...
│   ├── src/                  # Startup code & system initialization
│   │   ├── startup.c         # Reset handler, vector table
│   │   └── system_stm32f4xx.c
│   └── linker/
│       └── stm32f411.ld      # Linker script (Flash + SRAM layout)
│
├── Projects/                 # 12 progressive learning projects
│   ├── 01_Blinky_delay/
│   │   ├── main.c
│   │   └── makefile
│   └── ...                   # Each project is self-contained
│
├── docs/                     # Reference documentation
│   ├── notes.md              # Personal master reference notes
│   ├── STM32F411_Reference_Manual.pdf
│   ├── Arm Cortex-M4 Generic User Guide.pdf
│   └── ...
│
└── rules.mk                  # Shared build rules (toolchain, flags, targets)
```

---

## Core Programming Pattern

Every peripheral follows the same register-level access pattern:

```c
// 1. Enable peripheral clock via RCC
volatile uint32_t *pRCC_AHB1ENR = (volatile uint32_t *)0x40023830;
*pRCC_AHB1ENR |= (1 << 2);   // Enable GPIOC clock

// 2. Configure the peripheral register
volatile uint32_t *pGPIOC_MODER = (volatile uint32_t *)0x40020800;
*pGPIOC_MODER &= ~(3 << 26); // Clear mode bits for pin 13
*pGPIOC_MODER |=  (1 << 26); // Set as output

// 3. Drive the hardware
volatile uint32_t *pGPIOC_ODR = (volatile uint32_t *)0x40020814;
*pGPIOC_ODR ^= (1 << 13);    // Toggle LED
```

No magic. No abstraction. Just memory addresses and bit manipulation.

---

## Concepts Covered

- **Clock System (RCC)** — Enabling and gating peripheral clocks (AHB1, APB1, APB2)
- **GPIO** — Mode register, output data register, input data register, alternate function selection
- **EXTI** — External interrupt lines, SYSCFG routing, edge detection
- **NVIC** — Interrupt priority, enabling/disabling IRQs, pending flags
- **Timers** — Prescaler, auto-reload register, update events, shadow registers
- **PWM** — Output compare mode, capture/compare registers, duty cycle math
- **UART** — Baud rate calculation, TX/RX modes, interrupt-driven I/O, ring buffers
- **SPI** — Master mode, clock polarity/phase, data frame format
- **Linker Scripts** — Flash and SRAM memory region layout, section placement
- **Startup Code** — Reset handler, vector table, `.bss` zero-fill, `.data` copy

---

## How to Build

### Prerequisites

- [STM32CubeCLT](https://www.st.com/en/development-tools/stm32cubeclt.html) (includes ARM GCC toolchain)
- GNU Make

### Build a project

```bash
cd Projects/01_Blinky_delay
make
```

Output: `build/output.elf` and `build/output.bin`

### Flash to hardware

Use STM32CubeProgrammer or OpenOCD:

```bash
# ST-Link via STM32CubeProgrammer CLI
STM32_Programmer_CLI -c port=SWD -w build/output.bin 0x08000000 -rst
```

---

## Reference Documents

All datasheets and reference manuals are in the [`docs/`](docs/) folder:

| Document | Description |
|----------|-------------|
| `STM32F411_Reference_Manual.pdf` | Complete peripheral register reference |
| `stm32f411_data_sheet.pdf` | Electrical characteristics, pinout |
| `stm32F411_programming_manual.pdf` | Cortex-M4 instruction set & system registers |
| `Arm Cortex-M4 Generic User Guide.pdf` | ARM core architecture guide |
| `Arm Cortex-M4 Processor Datasheet.pdf` | Core processor specification |
| `notes.md` | Personal annotated notes — formulas, patterns, debugging checklists |

---

## Skills Demonstrated

- Bare-metal C programming for ARM Cortex-M4
- Direct peripheral register manipulation (no HAL/LL drivers)
- Interrupt-driven architecture design
- Custom driver development with clean header/source separation
- GNU Make build system configuration
- ARM linker script authoring
- Embedded debugging and hardware troubleshooting
