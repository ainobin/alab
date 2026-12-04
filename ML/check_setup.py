import sys
import importlib

print("Python version:", sys.version.split()[0])
print("Python location:", sys.executable)
print()

libraries = [
    ("pandas", "pandas"),
    ("numpy", "numpy"),
    ("scipy", "scipy"),
    ("matplotlib", "matplotlib"),
    ("sklearn", "scikit-learn"),
]

missing = []
for module, package in libraries:
    try:
        lib = importlib.import_module(module)
        print("OK       ", package, lib.__version__)
    except ImportError:
        print("MISSING  ", package)
        missing.append(package)

print()
if missing:
    print("Install the missing libraries with this command:")
    print("python -m pip install " + " ".join(missing))
else:
    print("Everything is installed. You can run the problems now.")
