#include <stdio.h>
#include "ring_buffer.h"

static int passed = 0;
static int failed = 0;

/* Prints PASS/FAIL for one check and keeps a running total. */
static void check(bool condition, const char *name) {
    if (condition) {
        printf("  PASS: %s\n", name);
        passed++;
    } else {
        printf("  FAIL: %s\n", name);
        failed++;
    }
}

/* Test 1: a new buffer is empty, and popping from it fails. */
static void test_empty(void) {
    ring_buffer_t rb;
    uint8_t value;
    rb_init(&rb);

    printf("Test 1: empty buffer\n");
    check(rb_is_empty(&rb), "new buffer is empty");
    check(!rb_is_full(&rb), "new buffer is not full");
    check(!rb_pop(&rb, &value), "pop from empty buffer fails");
}

/* Test 2: fill the buffer to capacity; one more push fails. */
static void test_full(void) {
    ring_buffer_t rb;
    bool all_pushed = true;
    rb_init(&rb);

    printf("Test 2: fill to capacity\n");
    for (uint8_t i = 0; i < RB_SIZE; i++) {
        if (!rb_push(&rb, i)) {
            all_pushed = false;
        }
    }
    check(all_pushed, "8 pushes succeed");
    check(rb_is_full(&rb), "buffer reports full");
    check(!rb_push(&rb, 99), "9th push fails");
}

/* Test 3: bytes come out in the same order they went in (FIFO). */
static void test_fifo_order(void) {
    ring_buffer_t rb;
    uint8_t value;
    bool in_order = true;
    rb_init(&rb);

    printf("Test 3: FIFO order\n");
    for (uint8_t i = 0; i < RB_SIZE; i++) {
        rb_push(&rb, i * 10);            /* push 0, 10, 20, ... 70 */
    }
    for (uint8_t i = 0; i < RB_SIZE; i++) {
        if (!rb_pop(&rb, &value) || value != i * 10) {
            in_order = false;
        }
    }
    check(in_order, "8 pops return 0, 10, 20 ... 70 in order");
    check(rb_is_empty(&rb), "buffer is empty again");
}

/* Test 4: wrap-around. Push 5, pop 3, push 6, then pop everything.
 * head and tail both pass the end of the array, so this checks the % logic. */
static void test_wrap_around(void) {
    ring_buffer_t rb;
    uint8_t value;
    bool in_order = true;
    uint8_t expected = 3;                 /* 0, 1, 2 are popped first */
    int popped = 0;
    rb_init(&rb);

    printf("Test 4: wrap-around\n");
    for (uint8_t i = 0; i < 5; i++) {
        rb_push(&rb, i);                  /* buffer holds 0 1 2 3 4 */
    }
    for (int i = 0; i < 3; i++) {
        rb_pop(&rb, &value);              /* removes 0 1 2 */
    }
    for (uint8_t i = 5; i < 11; i++) {
        rb_push(&rb, i);                  /* adds 5..10, wrapping past slot 7 */
    }
    check(rb_is_full(&rb), "buffer is full after wrapping (2 left + 6 new = 8)");

    while (rb_pop(&rb, &value)) {
        if (value != expected) {
            in_order = false;
        }
        expected++;
        popped++;
    }
    check(in_order, "pops return 3, 4, 5 ... 10 in order");
    check(popped == 8, "exactly 8 bytes popped");
}

int main(void) {
    test_empty();
    test_full();
    test_fifo_order();
    test_wrap_around();

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}