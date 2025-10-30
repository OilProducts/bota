#!/usr/bin/env python3
import asyncio


async def handler(reader: asyncio.StreamReader, writer: asyncio.StreamWriter) -> None:
    writer.write(b"!")
    await writer.drain()
    peer = writer.get_extra_info("peername")
    print(f"Accepted connection from {peer}")
    try:
        while True:
            data = await reader.read(64)
            if not data:
                print("Client closed connection")
                return
            print("MicroPython sent:", data)
            writer.write(data)
            await writer.drain()
    finally:
        writer.close()
        await writer.wait_closed()
        print(f"Connection from {peer} closed")


async def main() -> None:
    server = await asyncio.start_server(handler, host="127.0.0.1", port=4444)
    addresses = ", ".join(str(sock.getsockname()) for sock in server.sockets or [])
    print(f"Echo server listening on {addresses}")
    async with server:
        await server.serve_forever()


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print("Echo server interrupted, exiting.")
