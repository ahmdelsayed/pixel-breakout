# Building Pixel Breakout

The game is one source file, `src/breakout.cpp`, and it needs two things: a C++ compiler and freeglut (the library that opens the window and gives us the keyboard and the timer). There is no prebuilt binary in this repository; build it with the steps below.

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

## Checking a build

Run it and check the four things the game does:

- the window opens at 800 by 600 with the dark blue background, the border, and 24 bricks in four coloured rows;
- the left and right arrow keys slide the paddle, and it stops at both walls;
- Space launches the ball, and the ball breaks bricks and bounces off the side walls and the ceiling;
- a missed ball comes back and sits on the paddle, and the wall is rebuilt when the last brick is broken.
