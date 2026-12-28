# STM32 Drivers

Bare-metal embedded C drivers for the STM32 Nucleo-F446RE, written from scratch.

## Modules

| Module | Status | Description |
|---|---|---|
| `ring_buffer/` | Done | Fixed-size circular FIFO buffer (no dynamic memory), used for buffering UART data |
| `uart/` | Planned | Interrupt-driven UART driver using the ring buffer |
| `sensor/` | Planned | I2C/SPI driver for a BME280 sensor |

## Ring buffer

A fixed-size FIFO queue of bytes. `head` marks where the next byte is written and `tail`
where the next byte is read. Both wrap around using modulo arithmetic, so data is never
shifted in memory, and push/pop run in constant time.

### Run the tests

    gcc -Wall -Wextra -g -I ring_buffer tests/test_ring_buffer.c ring_buffer/ring_buffer.c -o rb_test
    ./rb_test

Tests cover the empty and full states, FIFO ordering, and wrap-around.