#ifndef QUIREWISE_BASE_RUNTIME_H
#define QUIREWISE_BASE_RUNTIME_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/*! ABI version of the runtime types; compare with qw_runtime_abi_version(). */
#define QUIREWISE_BASE_RUNTIME_ABI_VERSION 1u
/*! Status codes shared by the runtime buffer helpers. */
typedef enum QwBaseRuntimeStatus { QWBASE_RUNTIME_OK=0, QWBASE_RUNTIME_INVALID_ARGUMENT=-1, QWBASE_RUNTIME_OUT_OF_MEMORY=-2, QWBASE_RUNTIME_RESOURCE_LIMIT=-3 } QwBaseRuntimeStatus;
/*! Malloc-owned byte buffer returned by qw_runtime_buffer_alloc(). */
typedef struct QwBaseRuntimeBuffer { uint8_t *data; size_t size; } QwBaseRuntimeBuffer;
/*! Return the ABI version compiled into the installed runtime package. */
uint32_t qwbase_runtime_abi_version(void);
/*! Allocate a zero-filled buffer of size bytes; release with
 *  qwbase_runtime_buffer_free(). Returns QWBASE_RUNTIME_INVALID_ARGUMENT for a NULL
 *  output and QWBASE_RUNTIME_OUT_OF_MEMORY when the allocation fails. */
QwBaseRuntimeStatus qwbase_runtime_buffer_alloc(size_t size, QwBaseRuntimeBuffer *out);
/*! Release a buffer returned by qw_runtime_buffer_alloc(); NULL is accepted
 *  and the struct is reset so a second call is safe. */
void qwbase_runtime_buffer_free(QwBaseRuntimeBuffer *buffer);
/*! Return a static human-readable name for a runtime status code. */
const char *qwbase_runtime_status_string(QwBaseRuntimeStatus status);
#ifdef __cplusplus
}
#endif
#endif
