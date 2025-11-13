#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    void *buffer;
    size_t element_size;
    size_t capacity; // in elements
    volatile size_t head; // write index
    volatile size_t tail; // read index
} ring_buffer_t;

int rb_init(ring_buffer_t *rb, void *mem, size_t elem_size, size_t capacity);
size_t rb_write(ring_buffer_t *rb, const void *data, size_t count);
size_t rb_read(ring_buffer_t *rb, void *data, size_t count);
size_t rb_available_to_read(const ring_buffer_t *rb);
size_t rb_available_to_write(const ring_buffer_t *rb);
void   rb_reset(ring_buffer_t *rb);

#endif // RING_BUFFER_H
