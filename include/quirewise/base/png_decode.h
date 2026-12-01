#ifndef QW_PNG_DECODE_H
#define QW_PNG_DECODE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Decodes a PNG image (colour types 0/2/3/4/6, bit depths 1/2/4/8/16,
 * non-interlaced) into a newly allocated RGB24 buffer. Returns 1 on success. */
int qwbase_png_decode_rgb8(const uint8_t *data, size_t size,
                           uint8_t **out_pixels, uint32_t *out_width,
                           uint32_t *out_height);

#ifdef __cplusplus
}
#endif

#endif /* QW_PNG_DECODE_H */