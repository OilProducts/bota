Place external dependencies here. For the MicroPython runtime:

```bash
git submodule add https://github.com/micropython/micropython.git third_party/micropython
git submodule update --init --recursive
```

or clone manually:

```bash
git clone https://github.com/micropython/micropython.git third_party/micropython
make -C third_party/micropython submodules
```
