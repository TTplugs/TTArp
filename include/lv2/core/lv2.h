#ifndef LV2_CORE_LV2_H
#define LV2_CORE_LV2_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef void* LV2_Handle;
typedef struct LV2_Feature { const char* URI; const void* data; } LV2_Feature;
typedef struct LV2_Descriptor {
 const char* URI;
 LV2_Handle (*instantiate)(const struct LV2_Descriptor*, double, const char*, const LV2_Feature* const*);
 void (*connect_port)(LV2_Handle, uint32_t, void*);
 void (*activate)(LV2_Handle); void (*run)(LV2_Handle, uint32_t); void (*deactivate)(LV2_Handle);
 void (*cleanup)(LV2_Handle); const void* (*extension_data)(const char*);
} LV2_Descriptor;
#define LV2_SYMBOL_EXPORT __attribute__((visibility("default")))
#ifdef __cplusplus
}
#endif
#endif
