# Bota Embed Prototype

This repository demonstrates how to embed MicroPython and run a frozen
asyncio workload that talks to a TCP service on `127.0.0.1:4444`. The
project is organised so that all Bota-specific glue lives under
`ports/bota_embed`, frozen Python modules sit in `frozen/`, helper
scripts live in `scripts/`, and upstream MicroPython is treated as an
external dependency housed in `third_party/`.

## Prerequisites
- GCC or Clang, GNU Make, and a POSIX environment (Linux or macOS)
- A checkout of MicroPython available at `third_party/micropython`. If
  you prefer submodules:
  ```bash
  git submodule add https://github.com/micropython/micropython.git third_party/micropython
  git submodule update --init --recursive
  ```
  or clone manually and optionally run `make -C third_party/micropython submodules`.

## Build Steps
1. Run `make init` to generate `build/micropython_embed`, a copy of the
   MicroPython embed port tailored by `ports/bota_embed/micropython_embed.mk`.
2. Build the host binary with `make`. This produces `embed`, a small ELF
   that links against the generated MicroPython runtime and the frozen
   modules under `frozen/`.

You can clean the build products with `make clean`.

## Minimal Demonstration
`bota_core.core.main_init()` (frozen into the firmware) immediately tries to
open a client connection to `127.0.0.1:4444`, reads one byte, and then mirrors
whatever the peer sends by forwarding it to an asyncio echo coroutine. To see
it in action:

1. In a separate terminal start a tiny echo server that sends a greeting byte
   when the client connects:

   ```bash
   python3 - <<'PY'
   import asyncio

   async def handler(reader, writer):
       writer.write(b'!')
       await writer.drain()
       try:
           while data := await reader.read(16):
               print("MicroPython sent:", data)
               writer.write(data)
               await writer.drain()
       finally:
           writer.close()
           await writer.wait_closed()

   async def main():
       server = await asyncio.start_server(handler, "127.0.0.1", 4444)
       addr = ", ".join(str(sock.getsockname()) for sock in server.sockets)
       print("Echo server listening on", addr)
       async with server:
           await server.serve_forever()

   asyncio.run(main())
   PY
   ```

2. Return to this project directory and run `./embed`. You should see logs such
   as `main_init`, `Calling open_connection`, and `echo_task created`. When you
   type into the server terminal, the MicroPython client will print received
   data and send it back for the server to display.

To rebuild after editing Python modules in `frozen/`, rerun `make` to
regenerate the firmware image. If you add or remove files, also rerun
`make init` so the frozen manifest is rebuilt.

## TODO
- Enable a bundled `select`/`uselect` provider so the frozen asyncio stack
  can run without relying on the host libc.
