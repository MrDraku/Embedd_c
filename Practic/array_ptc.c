#include<stdio.h>
#include<stdint.h>
uint16_t cal_average(const uint16_t *samples, uint8_t len){
    uint32_t sum = 0; // prevent overflow 
    for (uint8_t i = 0; i < len; i++) {
    printf("i=%u | Address: %p | Value: %u\n", i, (void *)(samples + i), *(samples + i));
    sum += *(samples + i);
}
    return (uint16_t)(sum/len);
}
int main (void){
    uint16_t samples[6] = {100,200,300,400,500,600};
    uint16_t average = cal_average(samples, 6);
    printf ("Average is :: %u\n", average);
}