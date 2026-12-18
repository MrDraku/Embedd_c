#include<stdint.h>
#include<stdio.h>
int main (void){
    uint8_t var = 0x00;
    
    var |= (3<< 0); // var|=3;
    var |=  (5<<4);  // set bits 
    uint8_t channel = ( var >> 4) & 0x07 ;
    printf (" old Channel is :: %u\n", channel);
    //var &= ~(2<< 4); // clearing bits 4-6 -> , bug only cleared bit 5
    // clear -Then _set , clear by all -1's mask  , befor set 
    var &= ~(0x07 << 4); // cleared all 3 -> 4,5,6
    var |= (2 <<4); // set bit 4-6 to 2
    channel =(var>>4) & 0x07;
    printf (" new Channel is :: %u\n", channel);
    

    printf (" The vareable cofigeration is :: 0x%X\n",var);
}
