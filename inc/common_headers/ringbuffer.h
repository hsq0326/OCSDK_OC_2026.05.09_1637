#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Error code definitions
typedef enum {
    RINGBUFFER_SUCCESS = 0,              // Operation successful
    RINGBUFFER_ERROR_NULL_POINTER = -1,  // Null pointer error
    RINGBUFFER_ERROR_INVALID_SIZE = -2,  // Invalid size error
    RINGBUFFER_ERROR_INVALID_PARAM = -3, // Invalid parameter error
    RINGBUFFER_ERROR_MEMORY = -4         // Memory allocation error
} ringbuffer_error_t;

typedef struct {
    uint8_t *buffer;     // Buffer pointer
    size_t size;         // Buffer size
    size_t read_pos;     // Read position
    size_t write_pos;    // Write position
    size_t count;        // Current data count
} ringbuffer_t;

/**
 * @brief Initialize the ring buffer
 * @param rb Double pointer to the ring buffer structure, will be allocated inside
 * @param size Size of the buffer to allocate
 * @return Error code
 */
ringbuffer_error_t ringbuffer_init(ringbuffer_t **rb, size_t size);

/**
 * @brief Deinitialize the ring buffer and free allocated memory
 * @param rb Double pointer to the ring buffer structure, will be set to NULL after deinitialization
 * @return Error code
 */
ringbuffer_error_t ringbuffer_deinit(ringbuffer_t **rb);

/**
 * @brief Get the amount of readable data
 * @param rb Pointer to the ring buffer structure
 * @param readable_size Output parameter to store the amount of readable data
 * @return Error code
 */
ringbuffer_error_t ringbuffer_readable(const ringbuffer_t *rb, size_t *readable_size);

/**
 * @brief Get the amount of writable space
 * @param rb Pointer to the ring buffer structure
 * @param writable_size Output parameter to store the amount of writable space
 * @return Error code
 */
ringbuffer_error_t ringbuffer_writable(const ringbuffer_t *rb, size_t *writable_size);

/**
 * @brief Write data to the ring buffer
 * @param rb Pointer to the ring buffer structure
 * @param data Data to be written
 * @param len Length of data to be written
 * @param written_size Output parameter to store the actual amount of data written
 * @return Error code
 */
ringbuffer_error_t ringbuffer_write(ringbuffer_t *rb, const uint8_t *data, size_t len, size_t *written_size);

/**
 * @brief Read data from the ring buffer
 * @param rb Pointer to the ring buffer structure
 * @param data Buffer to store the read data
 * @param len Length of data to be read
 * @param read_size Output parameter to store the actual amount of data read
 * @return Error code
 */
ringbuffer_error_t ringbuffer_read(ringbuffer_t *rb, uint8_t *data, size_t len, size_t *read_size);

/**
 * @brief Peek data from the ring buffer without removing it
 * @param rb Pointer to the ring buffer structure
 * @param data Buffer to store the peeked data
 * @param len Length of data to be peeked
 * @param peek_size Output parameter to store the actual amount of data peeked
 * @return Error code
 */
ringbuffer_error_t ringbuffer_peek(ringbuffer_t *rb, uint8_t *data, size_t len, size_t *peek_size);

/**
 * @brief Skip data in the ring buffer
 * @param rb Pointer to the ring buffer structure
 * @param len Length of data to be skipped
 * @param skipped_size Output parameter to store the actual amount of data skipped
 * @return Error code
 */
ringbuffer_error_t ringbuffer_skip(ringbuffer_t *rb, size_t len, size_t *skipped_size);

/**
 * @brief Clear the ring buffer
 * @param rb Pointer to the ring buffer structure
 * @return Error code
 */
ringbuffer_error_t ringbuffer_clear(ringbuffer_t *rb);

#ifdef __cplusplus
}
#endif

#endif // RINGBUFFER_H 