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

void GPIO_int(void){
    RCC_APB2ENR |=(1u<<2);  // clk enabel 

    GPIOA->CRL &= ~(0xfu<<20);
    GPIOA->CRL |= (0xfu<<20) ;   
}
void LED_ON (void){
    GPIOA->ODR |= (1u << 5);
}
void LED_OFF (void){
   GPIOA->ODR &= ~(1u<< 5);
}

int main (void){
    GPIO_int ();
    while (1)
    {
        LED_ON();
    }
    

}