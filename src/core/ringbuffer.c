#include "ringbuffer.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

RingBuffer *ringbuffer_alloc(int size) {
    RingBuffer *rb = malloc(sizeof(RingBuffer));

    if (!rb) {
        return NULL;
    }

    rb->data = malloc(sizeof(float) * size);

    if (!rb->data) {
        free(rb);
        return NULL;
    }

    rb->size       = size;
    rb->write_head = 0;
    return rb;
}

int ringbuffer_available(RingBuffer *rb) {
    return rb->write_head - rb->read_head;
}

void ringbuffer_write(RingBuffer *rb, float *samples, int count) {
    for (int i = 0; i < count; i++) {
        rb->data[rb->write_head % rb->size] = samples[i];
        rb->write_head++;
    }
}

bool ringbuffer_read(RingBuffer *rb, float *dst, int dst_size) {
    if (ringbuffer_available(rb) < dst_size) {
        return false;
    }

    for (int i = 0; i < dst_size; i++) {
        dst[i] = rb->data[rb->read_head % rb->size];
        rb->read_head++;
    }
    return true;
}

void destroy_ringbuffer(RingBuffer *rb) {
    free(rb->data);
    free(rb);
}
