#ifndef RINGBUFFER_H
#define RINGBUFFER_H
#include <stdbool.h>

/// @brief A fixed-size circular buffer for audio samples.
typedef struct {
    float *data;    ///< Pointer to allocated sample data
    int size;       ///< Total capacity of the buffer
    int read_head;  ///< Current read position
    int write_head; ///< Current write position
} RingBuffer;

/// @brief Allocates and initializes a RingBuffer of given size.
/// @param size Capacity of the buffer in number of float samples
/// @return Pointer to newly allocated RingBuffer, or NULL if allocation fails
/// @note Caller must free resources using destroy_ringbuffer()
/// @see destroy_ringbuffer()
RingBuffer *ringbuffer_alloc(int size);

/// @brief Writes audio samples into the ring buffer.
/// @param rb Pointer to the RingBuffer (see RingBuffer)
/// @param samples Array of float samples to write
/// @param count Number of samples to write
/// @details Advances the write head by count positions. Wraps around if
/// necessary.
/// @see ringbuffer_read()
void ringbuffer_write(RingBuffer *rb, float *samples, int count);

/// @brief Returns the number of samples available for reading.
/// @param rb Pointer to the RingBuffer
/// @return Number of unread samples currently in the buffer
/// @see ringbuffer_read()
int ringbuffer_available(RingBuffer *rb);

/// @brief Reads samples from the ring buffer into a destination buffer.
/// @param rb Pointer to the RingBuffer
/// @param dst Destination array to read into
/// @param dst_size Number of samples to read
/// @return true if dst_size samples were successfully read, false if not enough
/// data available
/// @see ringbuffer_write()
bool ringbuffer_read(RingBuffer *rb, float *dst, int dst_size);

/// @brief Frees all resources allocated by ringbuffer_alloc().
/// @param rb Pointer to the RingBuffer to destroy
/// @see ringbuffer_alloc()
void destroy_ringbuffer(RingBuffer *rb);

#endif
