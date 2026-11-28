#ifndef QUIREWISE_BASE_CRYPTO_H
#define QUIREWISE_BASE_CRYPTO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum QwBaseCryptoStatus {
    QWBASE_CRYPTO_OK = 0,
    QWBASE_CRYPTO_ERR_INVALID_ARGUMENT = 1,
    QWBASE_CRYPTO_ERR_INVALID_MODULUS = 2,
    QWBASE_CRYPTO_ERR_OUT_OF_RANGE = 3
} QwBaseCryptoStatus;

/* ABI version 1.0.0, encoded as 0x00010000. */
uint32_t qwbase_crypto_abi_version(void);

/* Clear sensitive bytes through a volatile store. NULL is accepted only for size 0. */
void qwbase_crypto_secure_zero(void *memory, size_t size);

/* Digest bytes with MD5. A NULL data pointer is accepted only for size 0. */
QwBaseCryptoStatus qwbase_crypto_md5_digest(const void *data, size_t size,
                                    uint8_t digest[16]);

/* RIPEMD-128 one-shot digest (ISO/IEC 10118-3), used by MDict key blocks. */
QwBaseCryptoStatus qwbase_crypto_ripemd128(const uint8_t *data, size_t size,
                                   uint8_t digest[16]);

/* SHA-2 one-shot digests (FIPS 180-4). NULL data is accepted only for size 0. */
QwBaseCryptoStatus qwbase_crypto_sha256(const uint8_t *data, size_t size,
                                uint8_t out[32]);
/*! Compute SHA-384 of a byte range into out[48]. */
QwBaseCryptoStatus qwbase_crypto_sha384(const uint8_t *data, size_t size,
                                uint8_t out[48]);
/*! Compute SHA-512 of a byte range into out[64]. */
QwBaseCryptoStatus qwbase_crypto_sha512(const uint8_t *data, size_t size,
                                uint8_t out[64]);

/* Encrypt or decrypt AES-128/AES-256 ECB data in place. Size must be block
 * aligned. */
QwBaseCryptoStatus qwbase_crypto_aes128_ecb_encrypt(const uint8_t key[16],
                                            uint8_t *data, size_t size);
/*! Decrypt AES-128 ECB data in place; size must be a multiple of 16. */
QwBaseCryptoStatus qwbase_crypto_aes128_ecb_decrypt(const uint8_t key[16],
                                            uint8_t *data, size_t size);
/*! Decrypt AES-256 ECB data in place; size must be a multiple of 16. */
QwBaseCryptoStatus qwbase_crypto_aes256_ecb_decrypt(const uint8_t key[32],
                                            uint8_t *data, size_t size);

/* Decrypt 8-byte blocks with the 128-bit-key TEA variant used by QMC. */
QwBaseCryptoStatus qwbase_crypto_tea64_ecb_decrypt(const uint8_t key[16],
                                            uint8_t *data, size_t size);

/* Standard Blowfish ECB, in place. Key size is 4..56 bytes; data is block aligned. */
QwBaseCryptoStatus qwbase_crypto_blowfish_ecb_decrypt(const uint8_t *key,
                                               size_t key_size,
                                               uint8_t *data, size_t size);

/*
 * Generate the legacy Founder CEB RC4-like keystream. The key bytes are ORed
 * with 0xAA during setup, matching the container's variant.
 */
QwBaseCryptoStatus qwbase_crypto_founder_ceb_keystream(const uint8_t *key,
                                                size_t key_size,
                                                uint8_t *stream,
                                                size_t stream_size);

/*
 * Compute ciphertext^exponent mod modulus on fixed-width, 512-bit,
 * little-endian byte strings. Output is unchanged on failure.
 */
QwBaseCryptoStatus qwbase_crypto_rsa_mod_exp_512_le(
    const uint8_t ciphertext[64],
    const uint8_t exponent[64],
    const uint8_t modulus[64],
    uint8_t output[64]);

/*
 * Decrypt an in-place 3DES CFB64 buffer, or apply 3DES OFB64. The key is
 * three consecutive DES keys and the IV is an 8-byte DES block. Empty input
 * is a successful no-op when key and IV are valid.
 */
QwBaseCryptoStatus qwbase_crypto_3des_cfb64_decrypt(
    const uint8_t key[24],
    const uint8_t iv[8],
    uint8_t *data,
    size_t size);
/*! Encrypt or decrypt with 3DES-OFB64 in place. */
QwBaseCryptoStatus qwbase_crypto_3des_ofb64_crypt(
    const uint8_t key[24],
    const uint8_t iv[8],
    uint8_t *data,
    size_t size);

#ifdef __cplusplus
}
#endif

#endif
