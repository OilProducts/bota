/* This file is part of the MicroPython project, http://micropython.org/
 * The MIT License (MIT)
 * Copyright (c) 2022-2023 Damien P. George
 */

#include <stdlib.h>

#include "port/micropython_embed.h"
#include "py/stackctrl.h"


// Fukin' magic
// includes python code as a string
//const char * bootstrap_script =
//#include "bota_bootstrap.py"
//;

const char * bootstrap_script =
#include "uimpy.py"
;


// This array is the MicroPython GC heap.
static char heap[64 * 1024];

int main() {
#if MICROPY_STACK_CHECK
    // Set the stack limit, otherwise the default is zero and we will end up in
	// nlr_jump_fail() immediately.
    mp_stack_set_limit(10240* 8);
#endif
    // Initialise MicroPython.
    mp_embed_init(&heap[0], sizeof(heap));

    // Run the example scripts (they will be compiled first).
    mp_embed_exec_str(bootstrap_script);
    // mp_embed_exec_str(bota_init);

    // Deinitialise MicroPython.
    mp_embed_deinit();

    return 0;
}