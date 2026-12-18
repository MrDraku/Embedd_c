//Pointers & Pass-by-Reference (modifying Registers via functions)
#include<stdint.h>
#include<stdio.h>
void set_channel (uint8_t *reg, uint8_t channel){
    *reg &= ~(0x07 <<4); // ~(0111 0000) => 1000 1111 => clear bits 4-6
    *reg |= ((channel & 0x07) <<4); // masking (0x07) to prevent overflow
}
int main (void){
    uint8_t config = 0x53 ; // 0101 0011 => channel = 2 , flag 5 = 1
    set_channel (&config , 9);
    printf ("Updated Cofigaration :: 0x%02X\n", config);


    return 0;

}