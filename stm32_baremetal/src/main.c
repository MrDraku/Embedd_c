#include<stdint.h>
typedef struct
{
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR ;
    volatile uint32_t BSRR ;
    volatile uint32_t BRR ;
    volatile uint32_t LCKR ;
}GPIO_TypeDef;

// HRADWARE ADDRESS
#define RCC_APB2ENR (*(volatile uint32_t* )0x40021018u) //=> coveret addr -> create pointer -> dereference pointer  *(type*)address
#define GPIOA ((GPIO_TypeDef*)0x40010800u)

void GPIO_init(void){
    RCC_APB2ENR |=(1u<<2);  // clk enabel 

    GPIOA->CRL &= ~(0xfu<<20);
    GPIOA->CRL |= (0x1u<<20) ;    // 0010 -> gp push-pull o/p. 2Mhz
}
void LED_ON (void){
    GPIOA->BSRR |= (1u << 5);  // BSRR reg -> atomic GPIO set/reset opertion , pA5 H
}
void LED_OFF (void){
   GPIOA->BSRR &= ~(1u<< 21); // 16+5 = 21 
}

void delay (volatile uint32_t count){
    while ((count--))
    {
        
    }
    
}

int main (void){
    GPIO_init ();
    while (1)
    {
        LED_ON();
        delay(1000000);

        LED_OFF();
        delay(1000000);
    }
    

}