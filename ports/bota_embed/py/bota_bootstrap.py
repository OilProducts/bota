# define STRINGIFY(x) #x
# define STRCMT /*
"""*/
STRINGIFY(#R"(
#"""  # */
# undef STRCMT

import builtins
import sys

original_import = builtins.__import__


def new_module(name):
    global tmcall
    return tmcall(name)


class CustomImporter:
    def __init__(self):
        self.module_path_stack = []

    def import_module(self, name, globals=None, locals=None, fromlist=(), level=0):
        print("import_module", name, globals, locals, fromlist, level)
        print("module_path_stack", self.module_path_stack)
        # Handle module path based on import level
        if level == 0:
            self.module_path_stack.append(name)
            dot_path = self.module_path_stack[-(level + 1):]
        else:
            dot_path = self.module_path_stack[-level:] + [name]

        full_name = ".".join(dot_path).strip(".")
        print("dot_path", dot_path)

        if full_name in sys.modules:
            self.module_path_stack.pop()
            return sys.modules[full_name]

        try:
            mod = original_import(full_name, globals, locals, fromlist, 0)
            sys.modules[full_name] = mod
            return mod
        except Exception as e:
            print("dot_path", dot_path)
            print("module_path_stack", self.module_path_stack)
            print("Error importing", full_name, e)
            mod = self.handle_special_imports(full_name)
            return mod
        finally:
            # For absolute imports, pop the last module from the stack
            if level == 0:
                self.module_path_stack.pop()

    def handle_special_imports(self, name):
        # Your custom code to handle special imports
        print("special imports lololo")
        return None

importer = CustomImporter()
# def importer(name, globals=None, locals=None, fromlist=(), level=0):
#     custom_importer = CustomImporter()
#     return custom_importer.import_module(name, globals, locals, fromlist, level)

builtins.__import__ = importer.import_module

print('start bota_init from main.c')
import bota_core

yield bota_core.core.main_init()

print('finish bota_init from main.c')

# )")
