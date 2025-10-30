# Freeze everything under ../../frozen (relative to this file).
freeze("../../frozen")

# socket module, needed for bootstrap.
require("socket", unix_ffi=True)
