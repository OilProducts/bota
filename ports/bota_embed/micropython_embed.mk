# This file is part of the MicroPython project, http://micropython.org/
# The MIT License (MIT)
# Copyright (c) 2022-2023 Damien P. George

BUILD_VERBOSE = 1

PORT_ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
REPO_ROOT := $(abspath $(PORT_ROOT)/../..)

# Set the location of the top of the MicroPython repository.
MICROPYTHON_TOP ?= $(REPO_ROOT)/third_party/micropython

# Include modules from extmod in the output.
EMBED_EXTRA = extmod

# Subset of CPython socket module
MICROPY_PY_SOCKET = 1

# Include helper sources for the time module in the output.
EMBED_EXTRA += \
	shared/timeutils/timeutils.c \
	shared/timeutils/timeutils.h \
	shared/timeutils/modtime_mphal.h \
	shared/readline/readline.c \
	shared/readline/readline.h \
	extmod/vfs.h
EMBED_EXTRA += extmod/modselect.c

# include these in the QSTR search
SRC_QSTR += $(PORT_ROOT)/csrc/modsocket.c
SRC_QSTR += extmod/modselect.c


# Freeze Python modules.
FROZEN_MANIFEST ?= $(PORT_ROOT)/manifest.py

# Add C modules.
# Uncomment to include example user C modules.
# USER_C_MODULES ?= $(PORT_ROOT)/modules

# Make sure the custom configuration headers are visible.
CFLAGS += -I$(PORT_ROOT)/csrc

# micropython-lib and libm must both be initialized.
# this is commented out because i've been doing them manually
#GIT_SUBMODULES += lib/libm

# Include the main makefile fragment to build the MicroPython component.
include $(MICROPYTHON_TOP)/ports/embed/embed.mk
