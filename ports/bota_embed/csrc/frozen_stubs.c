#include <stdint.h>

// No frozen string modules are currently used, so provide empty tables to
// satisfy the linker when both MICROPY_MODULE_FROZEN_STR and
// MICROPY_MODULE_FROZEN_MPY are enabled.
const uint32_t mp_frozen_str_sizes[] = {0};
const char mp_frozen_str_content[] = {0};
