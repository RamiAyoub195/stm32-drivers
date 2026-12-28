#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>

#define RB_SIZE 8

typedef struct {
    uint8_t data[RB_SIZE];
    uint8_t head;   // where the next byte goes in
    uint8_t tail;   // where the next byte comes out
    uint8_t count;  // how many bytes are stored
} ring_buffer_t;

void rb_init(ring_buffer_t *rb);
bool rb_push(ring_buffer_t *rb, uint8_t byte);   // false if full
bool rb_pop(ring_buffer_t *rb, uint8_t *byte);   // false if empty
bool rb_is_full(const ring_buffer_t *rb);
bool rb_is_empty(const ring_buffer_t *rb);

#endif