@ /* comments we use (@ & /* */ )

.syntax unified 
.cpu cortex-m3
.thumb 

.global Reset_Handler  @ symbel defined in assembly, used by another file , so that linker can  resolve reffer

.section .isr_vector, "a", %progbits
.word _stackTop       @Initial stack pointer 
.word Reset_Handler   @ Rest handler Address

.section .text.Reset_Handler, "ax", %progbits 
.thumb_func
.type Reset_Handler, %function 

Reset_Handler :

 @ .data initialization
 ldr r0, =_sidata
 ldr r2, =_sdata
 ldr r3, =_edata
 copy_data :
  cmp r2,r3 
  beq data_done  
  ldr r1,[r0]
  str  r1,[r2]
  adds r0,r0, #4
  adds r2,r2, #4
  b copy_data
  data_done: 

  @.bss initialization 
  ldr r0, =_sbss
  ldr r2, =_ebss
  movs r1, #0
  clear_bss:
  cmp r0,r2
  beq bss_done 
  str r1, [r0]
  adds r0,r0, #4 
  b clear_bss
  bss_done:
 
  bl main       @Call the main function 

  stop :
  b stop        @Infinite loop 
  .size Reset_Handler, .-Reset_Handler


@ .cpu cortext -m3     -> Specifies the target CPU 
@ .thumb               -> Uses Thumb instructions section
@.global               -> Makes a symbel visible to the limker 
@.section .isr_vector  -> Create the vector table section 
@.word __stackTop      -> stores initial stack pointers
@.word Reset_Handler   -> Stores reset handler Address
@copy_data             -> .data initialization
@clear_bss             -> bss initialization
@ bl main              -> calls the c function 
@ b stop               -> Infinite loop if main returns
@.size Reset_Handler, .-Reset_Handler -> function size current Address - function start Address

/* This is a minimal educational startup file ,  configure clks,or provide the complite STM32 interupt vector table */
 