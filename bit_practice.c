#include<stdio.h>
#include<stdint.h>
int main (void){
    uint8_t var = 0x00;
      var |= (1<<2) ; // masking  , force n -> 1 , always (OR)
      var |= (1<<5);
      //var |= (1<<7); => it low , initial ...
      var &= ~(1<<2); // clearing bit  , alway  forces n -> 0 .
      var ^= (1<<7); // toggling 
     // var ^= (1<<7); second toggle 

      printf("Variable is :: 0x%X\n", var); // %X => Hex decimal 
      if (var &(1<<5)){
        printf ("Flag 5 is ON\n ");
        
      } else {
        printf ("Flage is OFF\n ");
      }
      return 0;



}