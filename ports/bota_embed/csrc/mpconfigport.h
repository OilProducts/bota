/* This file is part of the MicroPython project, http://micropython.org/
 * The MIT License (MIT)
 * Copyright (c) 2022-2023 Damien P. George
 */

#include <stdint.h>

typedef intptr_t mp_int_t; // must be pointer size
typedef uintptr_t mp_uint_t; // must be pointer size
typedef long mp_off_t;

#define MICROPY_MPHALPORT_H "mphalport.h"

// Include common MicroPython embed configuration.
//#include <port/mpconfigport_common.h>

#include <malloc.h>

// We need to provide a declaration/definition of alloca()
// unless support for it is disabled.
#if !defined(MICROPY_NO_ALLOCA) || MICROPY_NO_ALLOCA == 0
#if defined(__FreeBSD__) || defined(__NetBSD__)
#include <stdlib.h>
#else
#include <alloca.h>
#endif
#endif

// Use the same starting configuration as on most bare-metal targets.
#define MICROPY_CONFIG_ROM_LEVEL                (MICROPY_CONFIG_ROM_LEVEL_EXTRA_FEATURES)

// MicroPython configuration.
#define MICROPY_ENABLE_COMPILER                 (1)
#define MICROPY_ENABLE_GC                       (1)
#define MICROPY_PY_GC                           (1)
#define MICROPY_ENABLE_EXTERNAL_IMPORT (1)

#define MICROPY_MODULE_OVERRIDE_MAIN_IMPORT (1)
#define MICROPY_CPYTHON_COMPAT              (1)

#define MP_STATE_PORT MP_STATE_VM

// Assume that select() call, interrupted with a signal, and erroring
// with EINTR, updates remaining timeout value.
#define MICROPY_SELECT_REMAINING_TIME (1)

// Send raise KeyboardInterrupt directly from the signal handler rather than
// scheduling it into the VM.
#define MICROPY_ASYNC_KBD_INTR         (1)

#define MICROPY_PY_SYS_PLATFORM                 "embedded"
#define MICROPY_PY_OS_UNAME                     (1)
#define MICROPY_HW_BOARD_NAME                   "embedded"
#define MICROPY_HW_MCU_NAME                     "C"

// Enable floating point numbers and the math module.
#define MICROPY_FLOAT_IMPL                      (MICROPY_FLOAT_IMPL_FLOAT)

// Enable use of C libraries that need read/write/lseek/fsync, e.g. axtls.
#define MICROPY_STREAMS_POSIX_API      (1)

// REPL conveniences (disabled to keep the runtime minimal).
#define MICROPY_USE_READLINE                (0)
#define MICROPY_REPL_EMACS_WORDS_MOVE       (0)
#define MICROPY_REPL_EMACS_EXTRA_WORDS_MOVE (0)
#define MICROPY_USE_READLINE_HISTORY        (0)

// Configure the "os" module with extra unix features.
//#define MICROPY_PY_OS_INCLUDEFILE      "ports/unix/modos.c"
//#define MICROPY_PY_OS_ERRNO            (1)
//#define MICROPY_PY_OS_GETENV_PUTENV_UNSETENV (1)
//#define MICROPY_PY_OS_SEP              (1)
//#define MICROPY_PY_OS_SYSTEM           (1)
//#define MICROPY_PY_OS_URANDOM          (1)

// Enable the unix-specific "time" module.
#define MICROPY_PY_TIME                (1)
//#define MICROPY_PY_TIME_TIME_TIME_NS   (1)
//#define MICROPY_PY_TIME_CUSTOM_SLEEP   (1)
//#define MICROPY_PY_TIME_INCLUDEFILE    "ports/unix/modtime.c"


// The "select" module is enabled by default, but disable select.select().
#define MICROPY_PY_SELECT_POSIX_OPTIMISATIONS (1)
#define MICROPY_PY_SELECT_SELECT       (0)

// Enable more functions in the time module. Requires additions to EMBED_EXTRA,
// see micropython_embed.mk.
#define MICROPY_PY_TIME_GMTIME_LOCALTIME_MKTIME (1)
#define MICROPY_PY_TIME_TIME_TIME_NS            (1)
#define MICROPY_PY_TIME_INCLUDEFILE             "shared/timeutils/modtime_mphal.h"

// Requires shared/readline/readline.h, don't bother as we have no input.
#define MICROPY_PY_BUILTINS_INPUT               (0)
#define MICROPY_PY_BUILTINS_OPEN                (0)

// Requires MICROPY_EVENT_POLL_HOOK, don't bother as we have no pollable objects.
#define MICROPY_PY_SELECT                       (1)
#define MICROPY_PY_SELECT_SELECT                (0)

// Requires system poll.h
#define MICROPY_PY_SELECT_POSIX_OPTIMISATIONS   (1)


// Enable socket
#define MICROPY_PY_SOCKET                       (1)
#define MICROPY_PY_IO                            (0)

// On by default and works in this configuration, but disable it to avoid a
// linker error if you don't include extmod/moductypes.c in the build.
#define MICROPY_PY_UCTYPES                      (0)

// Enable the VFS, and enable the posix "filesystem".
#define MICROPY_ENABLE_FINALISER    (1)
#define MICROPY_VFS                 (0)
#define MICROPY_READER_VFS          (0)
#define MICROPY_HELPER_LEXER_UNIX   (1)
#define MICROPY_VFS_POSIX           (0)
#define MICROPY_READER_POSIX        (1)

// Allow overriding builtins
#define MICROPY_CAN_OVERRIDE_BUILTINS (1)
#define MICROPY_PY_ASYNCIO (0)


#define MICROPY_PY_ASYNCIO_TICKS (1)

// Can be enabled once either shared/runtime/sys_stdio_mphal.c or
// extmod/vfs_posix_file.c is included in the build.
#define MICROPY_PY_SYS_STDFILES                 (0)

// Can be enabled if you provide an implementation of
// mp_hal_set_interrupt_char() in mphal.c.
#define MICROPY_KBD_EXCEPTION                   (0)

// We have our own implementation of mp_hal_stdout_tx_strn_cooked().
#undef MP_PLAT_PRINT_STRN

// Or we go OOM super fast.
#define MICROPY_GC_SPLIT_HEAP               (1)
#define MICROPY_GC_SPLIT_HEAP_N_HEAPS       (4)

// Enable freezing of Python modules. These would be set automatically for the
// port build based on the presence of FROZEN_MANIFEST by py/mkrules.mk, but
// must be set explicitly for the application build.
#define MICROPY_MODULE_FROZEN_MPY               1
#define MICROPY_MODULE_FROZEN_STR               1
#define MICROPY_QSTR_EXTRA_POOL                 mp_qstr_frozen_const_pool
// must match MPY_TOOL_FLAGS or defaults for mpy-tool.py arguments
#define MICROPY_LONGINT_IMPL                    (MICROPY_LONGINT_IMPL_MPZ)
#define MPZ_DIG_SIZE                            (16)
