#ifndef QUIREWISE_BASE_JBIG2_H
#define QUIREWISE_BASE_JBIG2_H

/*
 * JBIG2 (ITU-T T.88) generic-region codec (first-party implementation).
 *
 * The encoder emits a complete single-page embedded stream: a page
 * information segment, one immediate generic region segment coded with the
 * MQ arithmetic coder (template 0), and end-of-page/end-of-file markers.
 *
 * The decoder also handles arithmetic symbol dictionaries (SDHUFF = 0,
 * SDREFAGG = 0) and text regions (SBHUFF = 0, SBREFINE = 0), which covers the
 * symbol-coded scans produced by common encoders; exported symbols feed text
 * regions through the referring segment numbers, including symbols imported
 * from referred-to dictionaries and retained arithmetic statistics. It accepts
 * page information (including striped pages whose height is initially
 * unknown), generic regions with templates 0-3, custom adaptive templates,
 * TPGDON and MMR, extension segments, the 8-byte file header sometimes
 * prepended to embedded streams, unknown-length final segments, text regions
 * in all four reference corners (including transposed text), refinement
 * regions (intermediate and immediate, including the auxiliary buffers used
 * by intermediate generic/text regions), and the page combination operators
 * OR/AND/XOR/XNOR/REPLACE. Symbol instances and symbol dictionaries may be
 * refinement coded (SBREFINE / SDREFAGG); aggregates of one or more
 * symbols are supported (the multi-symbol form uses a nested text region).
 *
 * Not implemented: Huffman variants, halftone and pattern dictionaries, and
 * the random-access file organisation (embedded and sequential streams are
 * supported). Such streams make the decoder fail
 * cleanly (return 0) so callers can fall back to a placeholder instead of
 * rendering garbage.
 *
 * Bitmaps are packed one bit per pixel, most significant bit first, 1 = black
 * ink, rows concatenated top to bottom and padded to a byte boundary.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define QUIREWISE_BASE_JBIG2_ABI_VERSION 1u

uint32_t qwbase_jbig2_abi_version(void);

/* Upper bound for qwbase_jbig2_encode output. */
size_t qwbase_jbig2_encode_bound(uint32_t width, uint32_t height);

/*
 * Encodes packed bilevel rows as a single-page JBIG2 stream.
 * `bits_size` must be at least ((width + 7) / 8) * height.
 * Returns 1 on success and writes the byte length through `out_size`.
 */
int qwbase_jbig2_encode(const uint8_t *bits, size_t bits_size, uint32_t width,
                        uint32_t height, uint8_t *out, size_t out_capacity,
                        size_t *out_size);

/*
 * Decodes a single-page JBIG2 stream into packed bilevel rows.
 * `width` and `height` must match the page information segment; the output
 * capacity must be at least ((width + 7) / 8) * height. On success the
 * function writes the page dimensions through `out_width`/`out_height`
 * (either pointer may be NULL).
 * Returns 1 on success, 0 for malformed or unsupported streams.
 */
int qwbase_jbig2_decode(const uint8_t *data, size_t size, uint32_t width,
                        uint32_t height, uint8_t *out, size_t out_capacity,
                        uint32_t *out_width, uint32_t *out_height);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_BASE_JBIG2_H */
