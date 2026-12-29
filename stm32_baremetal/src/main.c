#include<stdint.h>
typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDER;
    volatile uint32_t PUPDR ;
    volatile uint32_t IDR ;
    volatile uint32_t ODR ;
    volatile uint32_t BSRR ;
}GPIO_TypeDef;

// HRADWARE ADDRESS
#define RCC_AHB1ENR (*(volatile uint32_t* )0x40023830u) //=> coveret addr -> create pointer -> dereference pointer  *(type*)address
#define GPIOA ((GPIO_TypeDef*)0x40020000u)

void GPIO_init(void){
    RCC_AHB1ENR |=(1u<<0);  // clk enabel 
    (void)RCC_AHB1ENR ;   //short wait 

    GPIOA->MODER &= ~(3u<<10);
    GPIOA->MODER |= (0x1u<<10) ;   
}
void LED_ON (void){
    GPIOA->BSRR = (1u << 5);  // BSRR reg -> atomic GPIO set/reset opertion , pA5 H , = -> write-only 
}
void LED_OFF (void){
   GPIOA->BSRR = (1u<< 21); // 16+5 = 21 
}

void delay (volatile uint32_t count){
    while ((count--)) {}
    
}

int main (void){
    GPIO_init ();
    while (1)
    {
        LED_ON();
        delay(2000000);  

       LED_OFF();
       delay(1000000);  
    }
    

}