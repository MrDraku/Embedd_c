#include<stdint.h>
volatile uint32_t initialized_value = 0x12345678;
volatile uint32_t unnitialized_value ;
int main (void){
    volatile uint32_t counter = 0;
    while (1){
        counter++ ;
    }
}