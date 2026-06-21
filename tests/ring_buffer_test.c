#include "core/ringbuffer.h"
#include <stdio.h>

// static void test_ringbuffer() {
//     RingBuffer *rb = ringbuffer_alloc(10);

//     float samples[5] = {0, 1, 2, 3, 4};
//     ringbuffer_write(rb, samples, 5);

//     float dst[5];
//     bool success = ringbuffer_read(rb, dst, 5);
//     if (success) {
//         printf("Ring buffer read successful: ");
//         for (int i = 0; i < 5; i++) {
//             printf("%f ", dst[i]);
//         }
//         printf("\n");
//     } else {
//         printf("Ring buffer read failed: not enough data\n");
//     }
// }

// int main(void) {
//     test_ringbuffer();
//     return 0;
// }