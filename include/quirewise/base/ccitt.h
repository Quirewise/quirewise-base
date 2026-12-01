#ifndef QUIREWISE_BASE_CCITT_H
#define QUIREWISE_BASE_CCITT_H

/*
 * ITU-T T.4/T.6 Group 3 and Group 4 fax codec (first-party implementation).
 *
 * The codec operates on packed bilevel rows: one bit per pixel, most
 * significant bit first, 1 = black ink, rows concatenated top to bottom and
 * padded to a byte boundary. It is used by the PDF provider for
 * CCITTFaxDecode image streams (K < 0 is Group 4, K == 0 is one-dimensional
 * Group 3) and by the PDF writer for CCITTFaxDecode image embedding.
 *
 * Group 4 decoding supports the full two-dimensional mode set (Pass, V0,
 * VR1-3, VL1-3, Horizontal). Group 4 encoding emits horizontal-mode pairs
 * only: larger than an optimal encoder but simple, deterministic and valid;
 * a decoder at the other end still benefits from roughly 4-8x compression on
 * scanned text compared with a raw bitmap.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define QUIREWISE_BASE_CCITT_ABI_VERSION 1u

uint32_t qwbase_ccitt_abi_version(void);

/* Packed byte size of a width x height bilevel image. */
size_t qwbase_ccitt_row_bytes(uint32_t width);

/*
 * Decodes an ITU-T T.6 (Group 4) stream into packed bilevel rows.
 * `out_capacity` must be at least qwbase_ccitt_row_bytes(width) * height.
 * Returns 1 on success, 0 on invalid arguments or malformed input.
 */
int qwbase_ccitt_g4_decode(const uint8_t *data, size_t size, uint32_t width,
                           uint32_t height, uint8_t *out,
                           size_t out_capacity);

/*
 * Decodes one-dimensional Group 3 (PDF CCITTFaxDecode with K == 0) rows.
 * End-of-line markers are tolerated but not required.
 */
int qwbase_ccitt_g3_1d_decode(const uint8_t *data, size_t size, uint32_t width,
                              uint32_t height, uint8_t *out,
                              size_t out_capacity);

/* T.4 two-dimensional (K > 0) decoding and encoding. */
int qwbase_ccitt_g3_2d_decode(const uint8_t *data, size_t size, uint32_t width,
                              uint32_t height, uint8_t *out,
                              size_t out_capacity);

/* Upper bound for qwbase_ccitt_g3_2d_encode output. */
size_t qwbase_ccitt_g3_2d_bound(uint32_t width, uint32_t height);

int qwbase_ccitt_g3_2d_encode(const uint8_t *bits, size_t bits_size,
                              uint32_t width, uint32_t height, uint8_t *out,
                              size_t out_capacity, size_t *out_size);

/* Upper bound for qwbase_ccitt_g4_encode output. */
size_t qwbase_ccitt_g4_bound(uint32_t width, uint32_t height);

/* Upper bound for qwbase_ccitt_g3_1d_encode output (no EOL markers). */
size_t qwbase_ccitt_g3_1d_bound(uint32_t width, uint32_t height);

/*
 * Encodes packed bilevel rows as one-dimensional Group 3 (no end-of-line
 * markers, matching PDF CCITTFaxDecode with K == 0 and EndOfLine false).
 * Returns 1 on success and writes the byte length through `out_size`.
 */
int qwbase_ccitt_g3_1d_encode(const uint8_t *bits, size_t bits_size,
                              uint32_t width, uint32_t height, uint8_t *out,
                              size_t out_capacity, size_t *out_size);

/*
 * Encodes packed bilevel rows as ITU-T T.6. `bits_size` must be at least
 * qwbase_ccitt_row_bytes(width) * height. Returns 1 on success and writes the
 * byte length through `out_size`.
 */
int qwbase_ccitt_g4_encode(const uint8_t *bits, size_t bits_size,
                           uint32_t width, uint32_t height, uint8_t *out,
                           size_t out_capacity, size_t *out_size);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_BASE_CCITT_H */
