#include "ring_buffer.h"

static size_t advance(size_t idx, size_t amount, size_t capacity) {
    return (idx + amount) % capacity;
}

int rb_init(ring_buffer_t *rb, void *mem, size_t elem_size, size_t capacity) {
    if(!rb || !mem || elem_size == 0 || capacity < 2) return -1;
    rb->buffer = mem;
    rb->element_size = elem_size;
    rb->capacity = capacity;
    rb->head = rb->tail = 0;
    return 0;
}

size_t rb_available_to_read(const ring_buffer_t *rb) {
    size_t h = rb->head;
    size_t t = rb->tail;
    if(h >= t) return h - t;
    return rb->capacity - (t - h);
}

size_t rb_available_to_write(const ring_buffer_t *rb) {
    return rb->capacity - rb_available_to_read(rb) - 1; // keep one slot open
}

size_t rb_write(ring_buffer_t *rb, const void *data, size_t count) {
    size_t writable = rb_available_to_write(rb);
    if(count > writable) count = writable;
    const uint8_t *src = (const uint8_t*)data;
    for(size_t i=0;i<count;i++) {
        ((uint8_t*)rb->buffer)[rb->head * rb->element_size] = src[i * rb->element_size];
        // copy remaining bytes (element_size may be >1)
        for(size_t b=1;b<rb->element_size;b++) {
            ((uint8_t*)rb->buffer)[rb->head * rb->element_size + b] = src[i * rb->element_size + b];
        }
        rb->head = advance(rb->head, 1, rb->capacity);
    }
    return count;
}

size_t rb_read(ring_buffer_t *rb, void *data, size_t count) {
    size_t readable = rb_available_to_read(rb);
    if(count > readable) count = readable;
    uint8_t *dst = (uint8_t*)data;
    for(size_t i=0;i<count;i++) {
        for(size_t b=0;b<rb->element_size;b++) {
            dst[i * rb->element_size + b] = ((uint8_t*)rb->buffer)[rb->tail * rb->element_size + b];
        }
        rb->tail = advance(rb->tail, 1, rb->capacity);
    }
    return count;
}

void rb_reset(ring_buffer_t *rb) {
    rb->head = rb->tail = 0;
}
