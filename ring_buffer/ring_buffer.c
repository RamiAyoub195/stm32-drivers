#include "ring_buffer.h"

/*
    Initializes the ring buffer indexes and size at zero in the begining. 
*/
void rb_init(ring_buffer_t *rb){
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

/*
    Pushes into the ring buffer, returns false if the buffer is full and true if it was successfully pushed. 
*/

bool rb_push(ring_buffer_t *rb, uint8_t byte){
    if (rb_is_full(rb)){
        return false;
    }

    rb->data[rb->head] = byte;
    rb->head = (rb->head + 1) % RB_SIZE;
    rb->count++;
    return true;
}

/*
    Pops from the ring buffer, returns false if the buffer is empty and true if it was successfully popped. Also sets the previous tail value.
*/
bool rb_pop(ring_buffer_t *rb, uint8_t *byte){
    if (rb_is_empty(rb)){
        return false;
    }

    *byte = rb->data[rb->tail];
    rb->tail = (rb->tail + 1) % RB_SIZE;
    rb->count--;
    return true; 
}

/*
    Checks to see if the ring buffer is full. Returns true if full, false otherwise.  
*/
bool rb_is_full(const ring_buffer_t *rb){
    return rb->count == RB_SIZE;
}

/*
    Checks to see if the ring buffer is empty. Returns true is empty, false otherwise. 
*/
bool rb_is_empty(const ring_buffer_t *rb){
    return rb->count == 0;
}
