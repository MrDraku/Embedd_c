#include<stdio.h>
#include<stdint.h>
void set_led(uint8_t *reg , uint8_t pin ){
    *reg |=(1<<pin); 
}
void cl_led(uint8_t *reg , uint8_t pin ){
    *reg &= ~(1<<pin); 
}
int main(void){
    uint8_t led_reg = 00; // Leds off 
    set_led(&led_reg , 0); 
    set_led(&led_reg , 3);
    set_led(&led_reg , 7);
    cl_led(&led_reg , 3);
    printf("LED Register Status :: 0x%02X\n", led_reg);
    return 0;
}