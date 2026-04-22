ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    /* 1. The Code (Flash) */
    .text :
    {
        *(.isr_vector)   /* Vector Table must be first */
        *(.text)         /* Main code */
        *(.text*)        /* Merges .text.1, .text.2 etc */
        *(.rodata)       /* Read-only data */
        *(.rodata*)
        . = ALIGN(4);
        _etext = .;      /* End of code in Flash */
    } > FLASH

    /* 2. Initialized Data (Flash -> SRAM) */
    /* This defines _sidata, which your startup.c is looking for */
    _sidata = LOADADDR(.data);

    .data :
    {
        _sdata = .;      /* Start of RAM data */
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;      /* End of RAM data */
    } > SRAM AT> FLASH

    /* 3. Uninitialized Data (SRAM) */
    .bss :
    {
        _sbss = .;       /* Start of BSS */
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;       /* End of BSS */
    } > SRAM

    /* 4. The Stack Pointer */
    _estack = ORIGIN(SRAM) + LENGTH(SRAM);
}