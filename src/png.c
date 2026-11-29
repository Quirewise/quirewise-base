/* Minimal non-interlaced grayscale8 PNG encoder (no external dependency). */

#include "quirewise/base/png.h"

#include <stdlib.h>
#include <string.h>

#include "quirewise/base/compression.h"

#define QW_PNG_MAX_DIMENSION 262144u

typedef struct QwPngWriter {
    uint8_t *data;
    size_t capacity;
    size_t size;
    int failed;
} QwPngWriter;

static void qw_png_be32(uint8_t *out, uint32_t value) {
    out[0] = (uint8_t)(value >> 24);
    out[1] = (uint8_t)(value >> 16);
    out[2] = (uint8_t)(value >> 8);
    out[3] = (uint8_t)value;
}

static void qw_png_put(QwPngWriter *writer, const void *data, size_t size) {
    if (writer->failed || size > writer->capacity - writer->size) {
        writer->failed = 1;
        return;
    }
    memcpy(writer->data + writer->size, data, size);
    writer->size += size;
}

static void qw_png_put_be32(QwPngWriter *writer, uint32_t value) {
    uint8_t bytes[4];
    qw_png_be32(bytes, value);
    qw_png_put(writer, bytes, sizeof(bytes));
}

static void qw_png_chunk(QwPngWriter *writer, const char type[4],
                         const uint8_t *payload, size_t size) {
    uint8_t *crc_input;
    uint32_t crc;
    uint8_t length[4];
    qw_png_be32(length, (uint32_t)size);
    qw_png_put(writer, length, sizeof(length));
    qw_png_put(writer, type, 4u);
    if (payload != NULL && size > 0u) {
        qw_png_put(writer, payload, size);
    }
    crc_input = (uint8_t *)malloc(size + 4u);
    if (crc_input == NULL) {
        writer->failed = 1;
        return;
    }
    memcpy(crc_input, type, 4u);
    if (payload != NULL && size > 0u) {
        memcpy(crc_input + 4u, payload, size);
    }
    crc = qwbase_compression_crc32(crc_input, size + 4u);
    free(crc_input);
    qw_png_put_be32(writer, crc);
}

uint32_t qwbase_png_abi_version(void) {
    return QUIREWISE_BASE_PNG_ABI_VERSION;
}

size_t qwbase_png_gray8_bound(uint32_t width, uint32_t height) {
    size_t raw_size;
    size_t zlib_bound;
    if (width == 0u || height == 0u || width > QW_PNG_MAX_DIMENSION ||
        height > QW_PNG_MAX_DIMENSION ||
        height > SIZE_MAX / ((size_t)width + 1u)) {
        return 0u;
    }
    raw_size = ((size_t)width + 1u) * (size_t)height;
    zlib_bound = qwbase_compression_zlib_bound(raw_size);
    if (zlib_bound == SIZE_MAX) {
        return 0u;
    }
    /* signature + IHDR + IDAT + IEND and their chunk overhead */
    return 8u + 25u + 12u + zlib_bound + 12u;
}

int qwbase_png_encode_gray8(const uint8_t *pixels, uint32_t width,
                            uint32_t height, uint8_t *out,
                            size_t out_capacity, size_t *out_size) {
    static const uint8_t signature[8] = {0x89u, 'P', 'N', 'G', 0x0Du, 0x0Au,
                                         0x1Au, 0x0Au};
    QwPngWriter writer;
    uint8_t *raw;
    uint8_t *compressed;
    size_t raw_size;
    size_t zlib_capacity;
    size_t zlib_size = 0u;
    uint8_t ihdr[13];
    size_t row;
    if (pixels == NULL || out == NULL || out_size == NULL || width == 0u ||
        height == 0u || width > QW_PNG_MAX_DIMENSION ||
        height > QW_PNG_MAX_DIMENSION ||
        height > SIZE_MAX / ((size_t)width + 1u)) {
        return 0;
    }
    raw_size = ((size_t)width + 1u) * (size_t)height;
    raw = (uint8_t *)malloc(raw_size);
    if (raw == NULL) {
        return 0;
    }
    for (row = 0; row < height; row++) {
        raw[row * ((size_t)width + 1u)] = 0u; /* filter: none */
        memcpy(raw + row * ((size_t)width + 1u) + 1u,
               pixels + row * (size_t)width, width);
    }
    zlib_capacity = qwbase_compression_zlib_bound(raw_size);
    compressed = (uint8_t *)malloc(zlib_capacity);
    if (compressed == NULL ||
        !qwbase_compression_deflate_zlib(raw, raw_size, compressed,
                                         zlib_capacity, &zlib_size)) {
        free(raw);
        free(compressed);
        return 0;
    }
    free(raw);
    writer.data = out;
    writer.capacity = out_capacity;
    writer.size = 0u;
    writer.failed = 0;
    qw_png_put(&writer, signature, sizeof(signature));
    qw_png_be32(ihdr, width);
    qw_png_be32(ihdr + 4u, height);
    ihdr[8] = 8u;  /* bit depth */
    ihdr[9] = 0u;  /* color type: grayscale */
    ihdr[10] = 0u; /* compression method */
    ihdr[11] = 0u; /* filter method */
    ihdr[12] = 0u; /* interlace method */
    qw_png_chunk(&writer, "IHDR", ihdr, sizeof(ihdr));
    qw_png_chunk(&writer, "IDAT", compressed, zlib_size);
    qw_png_chunk(&writer, "IEND", NULL, 0u);
    free(compressed);
    if (writer.failed) {
        return 0;
    }
    *out_size = writer.size;
    return 1;
}
