#include<stdio.h>
#include<stdint.h>
#include<stdbool.h>
#define BUFFER_SIZE 4
typedef struct {
    uint8_t buffer[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} ring_buffer_t;
bool  rb_push(ring_buffer_t *rb, uint8_t data) {
    if (rb->count == BUFFER_SIZE) {
        return false; // Buffer full
    }
    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) % BUFFER_SIZE;
    rb->count++;
    return true;
}
bool rb_pop(ring_buffer_t *rb, uint8_t *out_byte) {
    if (rb->count == 0) {
        return false; // Buffer empty
    }
    *out_byte = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % BUFFER_SIZE; // Wrap around 
    rb->count--;
    return true;
}
int main (void){
    ring_buffer_t uart_rx ={0};
    // push 
    uint8_t  input_data[5] = {0x01, 0x02, 0x03, 0x04, 0x05};
    for (uint8_t i = 0; i < 5; i++) {
        if (rb_push (&uart_rx, input_data[i])){
            printf("Pushed :: 0x%02X (count = %u , Head = %u)\n",input_data[i],uart_rx.count,uart_rx.head);

        }else{
            printf("drooped :: 0x%02X (Buffer Full!!)\n",input_data[i]);

        }
}
// pop 2 oldest data out 
uint8_t rx_byte = 0;
for(uint8_t i = 0 ; i<2 ;i++);
if(rb_pop(&uart_rx, &rx_byte)){
    printf("Popped :: 0x%02X (count=%u , tail = %u )\n",rx_byte,uart_rx.count,uart_rx.tail);

}
//Push 0x05 again => wrapping 
if(rb_push(&uart_rx, 0x05)){
    printf("Wrapped & Pushed :: 0x05 (count =%u , head = %u, tail = %u,)\n",uart_rx.count,uart_rx.head,uart_rx.tail);

}
return 0;

}
