# Building Pixel Breakout

The game is one source file, `src/breakout.cpp`, and it needs two things: a C++ compiler and freeglut (the library that opens the window and gives us the keyboard and the timer).

## Run the ready build

The release zip already contains a working Windows build. Unzip it and double-click `Breakout.exe`; keep `libfreeglut.dll` in the same folder as the exe.

## Build on Windows (Visual Studio)

1. Install **Visual Studio** with the *Desktop development with C++* workload.
2. Get freeglut: in Visual Studio open **Project → Manage NuGet Packages**, search for `freeglut`, and install `freeglut` (the package includes the header, the import library and `freeglut.dll`).
3. Add `src/breakout.cpp` to the project.
4. The project must link `opengl32.lib` and `glu32.lib` (they come with Windows) — add them under **Project → Properties → Linker → Input → Additional Dependencies**.
5. Build and run. Copy `freeglut.dll` next to the produced `.exe` if it is not copied automatically.

The source includes `<GL/freeglut.h>`, which is what the freeglut package installs. If your setup only provides `<GL/glut.h>`, change that one include line.

## Build on Linux

```bash
sudo apt install build-essential freeglut3-dev
g++ src/breakout.cpp -o breakout -lGL -lGLU -lglut
./breakout
```

## Cross-compiling the Windows build from Linux

The `.exe` in the release was produced on Linux with MinGW-w64 and a freeglut built for Windows:

```bash
# 1. freeglut 3.4.0 for Windows (download the source from
#    https://github.com/freeglut/freeglut/releases and unpack it as freeglut-3.4.0)
cmake -S freeglut-3.4.0 -B freeglut-3.4.0/build-win \
      -DCMAKE_TOOLCHAIN_FILE=mingw.toolchain.cmake \
      -DFREEGLUT_BUILD_SHARED_LIBS=ON \
      -DFREEGLUT_BUILD_STATIC_LIBS=ON \
      -DFREEGLUT_BUILD_DEMOS=OFF
cmake --build freeglut-3.4.0/build-win -j4

# 2. the game
x86_64-w64-mingw32-g++ -O2 -mwindows -static-libgcc -static-libstdc++ \
    -Ifreeglut-3.4.0/include src/breakout.cpp -o Breakout.exe \
    -Lfreeglut-3.4.0/build-win/lib -lfreeglut -lopengl32 -lglu32 -lwinmm -lgdi32
```

`mingw.toolchain.cmake` is only there to tell CMake to use the MinGW compilers instead of the machine's own:

```cmake
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)
set(MINGW_PREFIX /usr/bin/x86_64-w64-mingw32-)
set(CMAKE_C_COMPILER   ${MINGW_PREFIX}gcc-posix)
set(CMAKE_CXX_COMPILER ${MINGW_PREFIX}g++-posix)
set(CMAKE_RC_COMPILER  ${MINGW_PREFIX}windres)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
```

`-mwindows` makes it a GUI program, so no console window opens behind the game. `-static-libgcc -static-libstdc++` means the exe does not need any extra compiler DLLs. That leaves `libfreeglut.dll` as the only file that has to travel with it.

## What the exe needs on a Windows machine

| File | Where it comes from |
| --- | --- |
| `Breakout.exe` | the build above |
| `libfreeglut.dll` | built from freeglut 3.4.0, must sit next to the exe |
| `opengl32.dll`, `glu32.dll` | part of Windows itself, nothing to ship |

## Checking a build

`objdump -p Breakout.exe | grep 'DLL Name'` lists every DLL the program loads. For this game it should show `KERNEL32.dll`, `msvcrt.dll`, `OPENGL32.dll`, `GLU32.dll` and `libfreeglut.dll` — the first four are Windows' own, so `libfreeglut.dll` is the only one you have to provide.
