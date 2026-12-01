#ifndef QUIREWISE_BASE_JP2_COMPAT_H
#define QUIREWISE_BASE_JP2_COMPAT_H

#include "quirewise/base/jp2.h"
#include "quirewise/base/status.h"

#include <stddef.h>
#include <stdint.h>

/* Internal entry points shared by the JP2 sources. */
int qwbase_jp2_validate_structure(const void *input, size_t size);
int qwbase_jp2_decode_internal_gray8_reduced(const void *input, size_t size,
                                             uint8_t resolution_reduction,
                                             QwBasePageImage *out_page);
int qwbase_jp2_decode_internal_gray8(const void *input, size_t size,
                                     QwBasePageImage *out_page);

#define QWBASE_JP2_MAX_DIMENSION ((size_t)32768u)
#define QWBASE_JP2_MAX_DECODED_PIXELS ((size_t)2000000u)

static inline int qwbase_jp2_dimensions_within_limits(uint32_t width,
                                                      uint32_t height)
{
    return width != 0u && height != 0u &&
           (size_t)width <= QWBASE_JP2_MAX_DIMENSION &&
           (size_t)height <= QWBASE_JP2_MAX_DIMENSION &&
           (size_t)width <=
               QWBASE_JP2_MAX_DECODED_PIXELS / (size_t)height;
}

static inline int qwbase_jp2_checked_size_mul(size_t left, size_t right,
                                              size_t *out)
{
    if (out == NULL) {
        return 0;
    }
    if (left != 0u && right > (size_t)-1 / left) {
        return 0;
    }
    *out = left * right;
    return 1;
}

#endif /* QUIREWISE_BASE_JP2_COMPAT_H */
