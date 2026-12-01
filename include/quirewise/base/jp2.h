#ifndef QUIREWISE_BASE_JP2_H
#define QUIREWISE_BASE_JP2_H

#include "quirewise/base/page_contract.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Returns 1 when the input looks like a JPEG 2000 (JP2) file. */
int qwbase_jp2_probe(const void *data, size_t size);

/* Decodes the first image of a JP2 container into an RGB24 page. */
int qwbase_jp2_decode_page(const void *data, size_t size,
                           QwBasePageImage *out_page);

#ifdef __cplusplus
}
#endif

#endif /* QUIREWISE_BASE_JP2_H */
