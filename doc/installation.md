# Installation {#installation}

[TOC]

## System Requirements

- CMake: `>= 4.5`
- Ninja: `>= 1.11`
- Conan:
  - `>= 3.25`
  - `>= 3.35` for the GitHub integration
- Compilers:
  - `clang` with `>= 22`
  - `gcc` with `>= 16`

## Conan Package Manager

[Conan package manager](https://conan.io) is the recommended approach to install this project and use it only as a library in your own program. The CLI program from this project cannot be installed via Conan.

### Install as a Conan Package with the Source

1. Git clone the repository:

   ```bash
   git clone https://github.com/YanzhaoW/centipede.cpp.git centipede
   ```

2. Create the Conan package from the source (in the project root directory):

   ```bash
   conan create . --build=missing
   ```

   This installs the project in the `~/.conan2` folder.

3. To consume this library from your program, add the library in the `conanfile.py`:

   ```python
   from conan import ConanFile
   from conan.tools.cmake import cmake_layout


   class CompressorRecipe(ConanFile):
       settings = "os", "compiler", "arch"
       generators = "CMakeToolchain", "CMakeConfigDeps"

   def requirements(self):
       self.requires("centipede/0.0.1", options={"shared": True})

   def layout(self):
       cmake_layout(self)

   ```

### Install as a Conan Package from GitHub (Experimental)

1. Make sure the Conan version has `>= 2.35`

   ```bash
   conan --version
   ```

2. Add the library in the `conanfile.py`:

   ```python
   from conan import ConanFile
   from conan.tools.cmake import cmake_layout


   class CompressorRecipe(ConanFile):
       settings = "os", "compiler", "arch", "build_type"
       generators = "CMakeToolchain", "CMakeConfigDeps"

   def requirements(self):
       self.requires("centipede/[*]", git="YanzhaoW/centipede.cpp@install")

   def layout(self):
       cmake_layout(self)

   ```

### Library Configurations in Conan

| Option             | Default | Description                   |
| :----------------- | :------ | :---------------------------- |
| `shared`           | true    | Build as static library       |
| `fPIC`             | true    | Enable `fPIC`                 |
| `enable_libassert` | true    | Enable `libassert` dependency |

Options can be changed in `conanfile.py`:

```python
def requirements(self):
   self.requires(
        "centipede/0.0.1",
        options={"shared": True, "fPIC": True, "enable_libassert": True},
    )

```

## Compile from Source

1. Git clone the repository:

   ```bash
   git clone https://github.com/YanzhaoW/centipede.cpp.git centipede
   ```

2. Go to the project and load all git submodules:

   ```bash
   cd centipede
   git submodule update --init --recursive
   ```

3. Compile and build the project:

   ```bash
   cmake --workflow --preset default
   ```
