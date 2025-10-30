# Architecture Overview

- `Makefile` orchestrates the host build. It pulls staged sources from
  `build/micropython_embed/` (generated via `make init`) and compiles the
  custom port code in `ports/bota_embed/csrc/`.
- `ports/bota_embed/micropython_embed.mk` wraps MicroPython's embed make
  fragment, copying the upstream runtime from `third_party/micropython`
  into `build/micropython_embed/` and freezing modules listed in
  `ports/bota_embed/manifest.py`.
- `ports/bota_embed/csrc/` contains all C glue required by the port:
  `main.c` bootstraps the VM, `mphal.c` provides HAL stubs, `modsocket.c`
  supplies the POSIX socket bindings, and the configuration headers live
  alongside them.
- `ports/bota_embed/py/` houses bootstrap scripts compiled into the
  binary via `#include` trickery.
- `ports/bota_embed/modules/` is the hook point for user-defined C
  modules; the `c_hello` example shows the expected layout.
- `frozen/` keeps Python sources that are compiled to bytecode and baked
  into the firmware via the manifest. Each directory maps to a Python
  package.
- `scripts/` contains helper utilities such as the sample echo server
  (`run_echo_server.py`).
- `tests/` is reserved for future smoke tests; see `tests/README.md` for
  guidelines.
- `third_party/micropython` should track an unmodified MicroPython tree
  (ideally via submodule) so upstream updates can be incorporated
  cleanly.
