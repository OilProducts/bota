print("Bota bootstrap")
import sys
print(sys.modules)
import asyncio
import socket



def listen():
    print("listening")
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    s.bind(('127.0.0.1', 4444))
    s.listen(5)
    conn, addr = s.accept()
    print("connected by", addr)


async def echo(reader, writer):
    print("echo")
    while True:
        print("awaiting data")
        data = await reader.read(16)
        print("data:", data)
        if not data:
            print('breaking')
            break
        print("received:", data)
        writer.write(data)
        await writer.drain()
    print("close")
    writer.close()


def set_global_exception():
    def handle_exception(loop, context):
        import sys
        sys.print_exception(context["exception"])
        print("exception!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!")
        sys.exit()
    loop = asyncio.get_event_loop()
    loop.set_exception_handler(handle_exception)

async def shutdown(shutdown_event):
    print("shutdown func called")
    await shutdown_event.wait()
    print("shutdown event set")

async def main():
    print("main")
    set_global_exception()
    shutdown_event = asyncio.Event()
    shutdown_task = asyncio.create_task(shutdown(shutdown_event))

    print('Calling open_connection')
    try:
        reader, writer = await asyncio.open_connection("127.0.0.1", 4444)
        print(await reader.read(1))
        print('open_connection returned')
    except BaseException as e:
        print("open_connection exception")
        print(e)
        raise e
    print('open_connection returned')
    echo_task = asyncio.create_task(echo(reader, writer))
    print('echo_task created')
    await shutdown_task


def main_init():
    print("main_init")
    # asyncio.get_event_loop().run_forever()
    try:
        asyncio.run(main())
        print("main ran")
    except Exception as e:
        print("main_init exception")
        print(e)
    finally:
        print("main_init finally")


