#include <quirewise/base/runtime.h>

#include <stdint.h>
#include <string.h>

int main(void)
{
    QwBaseRuntimeBuffer buffer;

    if (qwbase_runtime_abi_version() != QUIREWISE_BASE_RUNTIME_ABI_VERSION) {
        return 1;
    }

    memset(&buffer, 0, sizeof(buffer));
    if (qwbase_runtime_buffer_alloc(32, &buffer) != QWBASE_RUNTIME_OK) {
        return 2;
    }
    if (!buffer.data || buffer.size < 32) {
        return 3;
    }
    qwbase_runtime_buffer_free(&buffer);
    if (buffer.data != NULL || buffer.size != 0) {
        return 4;
    }

    if (strcmp(qwbase_runtime_status_string(QWBASE_RUNTIME_OK), "ok") != 0) {
        return 5;
    }
    if (strcmp(qwbase_runtime_status_string(QWBASE_RUNTIME_INVALID_ARGUMENT),
               "invalid argument") != 0) {
        return 6;
    }
    if (strcmp(qwbase_runtime_status_string(QWBASE_RUNTIME_OUT_OF_MEMORY),
               "out of memory") != 0) {
        return 7;
    }
    if (strcmp(qwbase_runtime_status_string(QWBASE_RUNTIME_RESOURCE_LIMIT),
               "resource limit") != 0) {
        return 8;
    }

    if (qwbase_runtime_buffer_alloc(4, NULL) != QWBASE_RUNTIME_INVALID_ARGUMENT) {
        return 9;
    }
    if (qwbase_runtime_buffer_alloc(0, &buffer) != QWBASE_RUNTIME_OK ||
        buffer.data != NULL || buffer.size != 0) {
        return 10;
    }

    return 0;
}
