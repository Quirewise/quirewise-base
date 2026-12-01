#ifndef QUIREWISE_BASE_JPEG_H
#define QUIREWISE_BASE_JPEG_H

/*
 * Minimal baseline JPEG decoder used by the PDF reader to composite DCT
 * image masks and to flip mirrored DCT images. Baseline sequential (SOF0/SOF1)
 * 8-bit frames with Huffman coding are supported; progressive and arithmetic
 * coding are not.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Decodes `data` into a tightly packed RGB24 buffer. On success *out_pixels
 * is a malloc-owned buffer released with qwbase_jpeg_free(). Returns 1 on
 * success and 0 on unsupported or malformed input. */
int qwbase_jpeg_decode_rgb8(const uint8_t *data, size_t size,
                            uint8_t **out_pixels, uint32_t *out_width,
                            uint32_t *out_height);

void qwbase_jpeg_free(void *pixels);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_BASE_JPEG_H */