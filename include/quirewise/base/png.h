#ifndef QUIREWISE_BASE_PNG_H
#define QUIREWISE_BASE_PNG_H

/*
 * Minimal PNG encoder (first-party, no external dependency).
 *
 * Used where an intermediate raster is needed inside the toolkit, for example
 * when a PDF image stream is decoded into the Document IR and must be carried
 * as a self-describing byte payload. Only non-interlaced grayscale and RGB
 * output is produced: 8 bits per sample, filter type 0 rows, DEFLATE (RFC 1951)
 * inside a zlib wrapper (RFC 1950), which is what the reader-side image
 * decoders of the other packages already understand.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define QUIREWISE_BASE_PNG_ABI_VERSION 1u

uint32_t qwbase_png_abi_version(void);

/* Upper bound for qwbase_png_encode_gray8 output. */
size_t qwbase_png_gray8_bound(uint32_t width, uint32_t height);

/*
 * Encodes width*height gray samples (row-major, no padding) as a PNG.
 * Returns 1 on success and writes the byte length through out_size.
 */
int qwbase_png_encode_gray8(const uint8_t *pixels, uint32_t width,
                            uint32_t height, uint8_t *out,
                            size_t out_capacity, size_t *out_size);

/* Upper bound for qwbase_png_encode_rgb8 output. */
size_t qwbase_png_rgb8_bound(uint32_t width, uint32_t height);

/*
 * Encodes width*height RGB triples (row-major, no padding) as a PNG.
 * Returns 1 on success and writes the byte length through out_size.
 */
int qwbase_png_encode_rgb8(const uint8_t *pixels, uint32_t width,
                           uint32_t height, uint8_t *out,
                           size_t out_capacity, size_t *out_size);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_BASE_PNG_H */
