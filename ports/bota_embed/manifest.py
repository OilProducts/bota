"""
To add asyncio (a pure python module) to the frozen bytecode, I used include().
"""

# Bota core functionality, multiplexing, command execution.
package("bota_core", base_path="frozen")

# asyncio module, pulled out of micropython to patch the imports.
include("frozen/asyncio")

# Example frozen script.
module("frozenhello.py", base_path="frozen")

# socket module, needed for bootstrap.
require("socket", unix_ffi=True)
