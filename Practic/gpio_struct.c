//reg -Level GPIO driver  (abstraction Layer (HAL) GPIO) 
#include<stdio.h>
#include<stdint.h>
typedef struct {
    volatile uint32_t MODER ; // GPIO offset 0x00 : Mode reg 
    volatile uint32_t IDR ; // GPIO offset 0x04 : Input Data reg
    volatile uint32_t ODR ; // GPIO offset 0x08 : Output Data reg
} GPIO_TypeDef;
void gpio_set_output (GPIO_TypeDef *gpiox, uint8_t pin){
    gpiox -> MODER &= ~(0x03u << (pin * 2)); // clear bits for pin
    gpiox-> MODER |= (0x01u << (pin *2)); // 01 = 0utput mode .
}
void gpio_toggle_pin(GPIO_TypeDef *gpiox, uint8_t pin){
    gpiox-> ODR ^= (0x01u << pin);
}
uint8_t gpio_read_pin(const GPIO_TypeDef *gpiox, uint8_t pin){
    return (uint8_t)(gpiox->IDR >> pin) & 0x01u; // shift and mask with 0x01u => for clean boolean value 0 or 1
}
int main (void){
    GPIO_TypeDef gpioa = {0}; 
    gpio_set_output (&gpioa, 5);
    gpio_toggle_pin (&gpioa, 5);
    printf("gpioa.MODER : 0x%08X\n", gpioa.MODER);
    printf ("gpioa.ODR : 0x%08X\n", gpioa.ODR);

    gpioa.IDR |= (1u <<13); // simulate input pin 13 is high
    if (gpio_read_pin(&gpioa,13) == 1){
        gpio_toggle_pin(&gpioa,5);
    }
    printf ("Button Pin 13 state :: %u\n", gpio_read_pin(&gpioa,13));
    printf ("LED pin 5 ODR :: 0x%08X\n", gpioa.ODR);
    return 0;

}