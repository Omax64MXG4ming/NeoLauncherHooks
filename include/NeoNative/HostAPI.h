#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NEO_NATIVE_ABI_VERSION 1

typedef void (*NeoNativeTask)(void* userdata);

typedef struct NeoNativeHostV1 {
    uint32_t abiVersion;
    uint32_t structSize;

    void* context;

    void (*log)(
        void* context,
        int level,
        const char* message
    );

    void (*runOnGameThread)(
        void* context,
        NeoNativeTask task,
        void* userdata
    );

} NeoNativeHostV1;

#ifdef __cplusplus
}
#endif
