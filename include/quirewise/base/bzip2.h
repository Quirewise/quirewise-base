#ifndef QUIREWISE_BASE_BZIP2_H
#define QUIREWISE_BASE_BZIP2_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Decompresses one complete bzip2 stream into exactly output_size bytes.
 * Returns 1 on success and 0 on malformed or unsupported input. */
int qwbase_bzip2_decompress(const uint8_t *input, size_t input_size,
                            uint8_t *output, size_t output_size);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_BASE_BZIP2_H */