# This file is part of the MicroPython project, http://micropython.org/
# The MIT License (MIT)
# Copyright (c) 2022-2023 Damien P. George
#
# This is a very simple makefile that demonstrates how to build the embed port.
# All it needs to do is build all *.c files in the micropython_embed directory.
# This makefile would be replaced with your custom build system
PROG = embed
PORT_DIR := ports/bota_embed
EMBED_DIR := build/micropython_embed

CFLAGS += -I.
CFLAGS += -I$(PORT_DIR)/csrc
CFLAGS += -I$(PORT_DIR)/py
CFLAGS += -I$(EMBED_DIR)
CFLAGS += -I$(EMBED_DIR)/port
CFLAGS += -Wall -g

SRC := $(wildcard $(PORT_DIR)/csrc/*.c)
SRC += $(wildcard $(EMBED_DIR)/*/*.c)
# Include generated sources such as frozen modules.
SRC += $(wildcard $(EMBED_DIR)/genhdr/*.c)
SRC := $(filter-out $(EMBED_DIR)/port/mphalport.c,$(SRC))
# Filter out lib because the files in there cannot be compiled separately, they
# are #included by other .c files.
SRC += $(filter-out $(EMBED_DIR)/lib/%.c,$(wildcard $(EMBED_DIR)/*/*/*.c))
OBJ := $(SRC:.c=.o)

SRC_QSTR += $(PORT_DIR)/csrc/modsocket.c
SRC_QSTR += $(EMBED_DIR)/extmod/modselect.c


all: $(PROG)

.PHONY: init clean
init:
	$(MAKE) -f $(PORT_DIR)/micropython_embed.mk PACKAGE_DIR=$(EMBED_DIR)
	cp third_party/micropython/extmod/vfs.h $(EMBED_DIR)/extmod/
	/bin/rm -rf $(EMBED_DIR)/shared/readline

$(PROG): $(OBJ)
	$(CC) -o $@ $^ -lm

rebuild-clean:
	/bin/rm -f $(OBJ) $(PROG)

clean:
	/bin/rm -rf build-embed/
	/bin/rm -rf $(EMBED_DIR)
	/bin/rm -f $(OBJ) $(PROG)
