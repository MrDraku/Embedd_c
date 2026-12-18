/* Entry point */
ENTRY(Reset_Handler)
/* STM32F103C8 memory configuration */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K
    RAM   (xrw) : ORIGIN = 0x20000000, LENGTH = 20K
}

/* Initial stack pointer */
_stackTop = ORIGIN(RAM) + LENGTH(RAM);
SECTIONS
{
    /* Interrupt vector table */
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > FLASH

    /* Program instructions and constants */
    .text :
    {
        *(.text*) /* * -> search across i/file .text* -> match .text and section .text.Reset_Handler */
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /* Initialized global and static variables */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    _sidata = LOADADDR(.data); 

    /* Uninitialized global and static variables */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM
}

 