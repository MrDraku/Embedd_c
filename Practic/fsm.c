// fms + hardware reg
#include<stdio.h>
#include<stdint.h>
typedef enum{
    STATE_IDEL,
    STATE_RUNINNG,
    STATE_ERROR
}systemstate_t;
// Hardware GPIO struct
typedef struct{
    volatile uint32_t MODER ;
    volatile uint32_t IDR ;
    volatile uint32_t ODR ;
}GPIO ;

//STATE UPDATE FUNCTION 
void update_system(systemstate_t *state, GPIO *gpiox, uint8_t event){
switch(*state){
   case STATE_IDEL:
 gpiox -> ODR &= ~((1u<<5) | (1u<< 6)) ;
   printf("State : IDEL \n");
   if(event == 1){
    *state = STATE_RUNINNG ;
   }
   break;
case STATE_RUNINNG:
gpiox ->ODR^= (1u<<5);
gpiox -> ODR &= ~(1u<<6);
printf("State : RUNNING \n");
if (event == 2){
    *state = STATE_ERROR;
}
break;
case STATE_ERROR:
gpiox -> ODR |= (1u << 6);
gpiox -> ODR &= ~(1u<< 5);
printf("State : ERROR  (Resetting ...\n");
if(event == 3){
    *state = STATE_IDEL ;
}
break;
}
}
int main (void){
    GPIO gpioa ={0} ;
    systemstate_t system_state = STATE_IDEL;
    gpioa.MODER |= (1u<<(5*2))|(1u<<(6*2));
    uint8_t events[5] = {1,2,3,1,2};
    for (uint8_t i = 0 ; i<5 ; i++){
        update_system(&system_state, &gpioa, events[i]);
        printf ("Tick %u | Event =%u | State=%d | ODR=0x%08X\n",i, events[i],system_state,gpioa.ODR) ;
    }
    return 0;
}
