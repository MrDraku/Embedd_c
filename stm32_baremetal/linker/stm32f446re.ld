/* Entry point */
ENTRY(Reset_Handler)

/* STM32F446RE memory configuration */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    RAM   (xrw) : ORIGIN = 0x20000000, LENGTH = 128K
}

/* Initial stack pointer */
_stackTop = ORIGIN(RAM) + LENGTH(RAM);

_mini_stack_size = 0x800;  /* can be changed later */
_mini_heap_size  = 0x000;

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
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    .ARM.extab :
    {
        *(.ARM.extab*)
    } > FLASH

    .ARM.exidx :
    {
        _exidx_start = .;
        *(.ARM.exidx*)
        _exidx_end = .;
    } > FLASH

    .preinit_array :
    {
        PROVIDE_HIDDEN(_preinit_array_start = .);
        KEEP(*(.preinit_array*))
        PROVIDE_HIDDEN(_preinit_array_end = .);
    } > FLASH

    .init_array :
    {
        PROVIDE_HIDDEN(_init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array*))
        PROVIDE_HIDDEN(_init_array_end = .);
    } > FLASH

    .fini_array :
    {
        PROVIDE_HIDDEN(_fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array*))
        PROVIDE_HIDDEN(_fini_array_end = .);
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

    ._user_heap_stack :
    {
        . = ALIGN(8);   /* required stack to be 8-byte aligned by AAPCS */
        . = . + _mini_heap_size;
        . = . + _mini_stack_size;
        . = ALIGN(8);
    } > RAM
}

ASSERT(
    _ebss + _mini_heap_size + _mini_stack_size <= ORIGIN(RAM) + LENGTH(RAM),
    "Error: RAM overflow"
);
