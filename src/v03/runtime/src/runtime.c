#include "quirewise/base/runtime.h"
#include <stdlib.h>
#include <string.h>
uint32_t qwbase_runtime_abi_version(void){return QUIREWISE_BASE_RUNTIME_ABI_VERSION;}
QwBaseRuntimeStatus qwbase_runtime_buffer_alloc(size_t size,QwBaseRuntimeBuffer *out){if(!out)return QWBASE_RUNTIME_INVALID_ARGUMENT;out->data=NULL;out->size=0;if(!size)return QWBASE_RUNTIME_OK;out->data=(uint8_t*)malloc(size);if(!out->data)return QWBASE_RUNTIME_OUT_OF_MEMORY;out->size=size;return QWBASE_RUNTIME_OK;}
void qwbase_runtime_buffer_free(QwBaseRuntimeBuffer *buffer){if(!buffer)return;free(buffer->data);buffer->data=NULL;buffer->size=0;}
const char *qwbase_runtime_status_string(QwBaseRuntimeStatus s){switch(s){case QWBASE_RUNTIME_OK:return "ok";case QWBASE_RUNTIME_INVALID_ARGUMENT:return "invalid argument";case QWBASE_RUNTIME_OUT_OF_MEMORY:return "out of memory";case QWBASE_RUNTIME_RESOURCE_LIMIT:return "resource limit";default:return "unknown";}}
