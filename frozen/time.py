_ticks = 0


def ticks_ms():
    global _ticks
    _ticks += 1
    return _ticks


def ticks_diff(a, b):
    return a - b


def ticks_add(a, b):
    return a + b
