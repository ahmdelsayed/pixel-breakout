# Pixel Breakout

**Breakout written from scratch in C++ and OpenGL.** No game engine, no sprites, no images. The border is drawn one pixel at a time with the DDA line algorithm, the ball is a midpoint circle, the bricks are plain `GL_QUADS`, and a 60 FPS timer moves everything. The code is written the same way as the course lab files, and every part of it is mapped back to its lab in [CODE-GUIDE.md](CODE-GUIDE.md).

[![Download for Windows](https://img.shields.io/badge/⬇%20Download%20for%20Windows-64--bit-2ea44f?style=for-the-badge&logo=windows&logoColor=white)](https://github.com/ahmdelsayed/pixel-breakout/releases/latest)
[![Source](https://img.shields.io/badge/View-breakout.cpp-1f6feb?style=for-the-badge&logo=cplusplus&logoColor=white)](src/breakout.cpp)

![C++](https://img.shields.io/badge/language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![OpenGL](https://img.shields.io/badge/graphics-OpenGL-5586A4?style=flat-square&logo=opengl&logoColor=white)
![freeglut](https://img.shields.io/badge/toolkit-freeglut%203.4-4B8BBE?style=flat-square)
![Windows](https://img.shields.io/badge/build-Windows%20x64-0078D6?style=flat-square&logo=windows&logoColor=white)

![A full game, played from the first launch to the last brick](screenshots/gameplay.gif)

## What it is

A single-window Breakout: a paddle at the bottom, a wall of 24 bricks at the top, and one ball. Break every brick and a fresh wall appears. Miss the ball and it goes back on the paddle, ready to launch again.

The whole game is one file, [breakout.cpp](src/breakout.cpp), just over 300 lines. Everything you see on screen is drawn with OpenGL primitives, so the game teaches the rasterisation algorithms from the course by using them for real: the walls are a line algorithm, the ball is a circle algorithm, and the bricks and paddle are quads.

## Download and play

**[⬇ Download Pixel Breakout for Windows (64-bit)](https://github.com/ahmdelsayed/pixel-breakout/releases/latest)** - one zip, about 430 KB.

1. Unzip it anywhere.
2. Double-click `Breakout.exe`.
3. Play.

There is nothing to install: the zip carries the game and the one library it needs (`libfreeglut.dll`), and they have to stay in the same folder. The same zip also sits in the repo at [release/pixel-breakout-windows-x64.zip](release/pixel-breakout-windows-x64.zip) if you would rather grab it from the file list. If Windows shows "Windows protected your PC", click **More info → Run anyway**; the exe is not code-signed.

## Controls

| Key | What it does |
| --- | --- |
| ← / → | Slide the paddle. Hold the key and the paddle keeps moving. |
| Space | Launch the ball. |
| Esc | Quit. |

The ball bounces off the side and top walls, breaks one brick per hit, and the angle it leaves the paddle at depends on where it lands: hit with the edge of the paddle and the ball goes off at an angle, hit with the middle and it goes almost straight up.

## Screenshots

| Ready to launch | Mid-game |
| --- | --- |
| ![Start](screenshots/start.png) | ![Playing](screenshots/play.png) |

![After a brick is broken](screenshots/bricks.png)

## How the code works

The code keeps the shape of the lab files: variables at the top of the file, one function per job, `init()` for the clear colour and the coordinates, `display()` to draw, `TimerFunction()` to move everything, and `main()` to start GLUT in the same order the labs use.

[CODE-GUIDE.md](CODE-GUIDE.md) goes through it part by part and says which lab each piece comes from. This is the short version.

### 1. Opening the window - lab 9

`main()` hands everything to freeglut:

```cpp
glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
glutInitWindowSize(WIN_W, WIN_H);
glutCreateWindow("Breakout");
init();
```

`GLUT_DOUBLE` gives the window two buffers: the game draws a whole frame into the back buffer and `glutSwapBuffers()` shows it in one go, so you never see half a frame. `init()` sets `gluOrtho2D(0, 800, 0, 600)`, so the game can talk in pixels: `(0, 0)` is the bottom-left corner and `(800, 600)` is the top-right.

### 2. The border - DDA line, lab 5

`drawLineDDA()` is the DDA algorithm from the line lab: work out `dx`, `dy`, the bigger of the two as `step`, then the increments `inx` and `iny`, and walk from the first point to the second with `glVertex2f` inside one `glBegin(GL_POINTS)`:

```cpp
if (abs(dx) > abs(dy)) {
	step = abs(dx);
}
else
{
	step = abs(dy);
}
inx = dx / step;
iny = dy / step;
```

The border is four calls to it. The lab file asks for the two points with `cin >>`; here the four corners are known, so they are passed as arguments.

### 3. The ball - midpoint circle, lab 6

`midPointCircleAlgo()` is the midpoint circle algorithm from the circle lab. It starts at the top of the circle, keeps a `decision` variable, and draws the eight symmetric points through `plot()`:

```cpp
void plot(int x, int y) {
	glVertex2i((int)ballX + x, (int)ballY + y);
}
```

`plot()` adds the ball position instead of a fixed centre, which is the only change from the lab. The ball is four of these circles one inside the other (radius 10, 7, 4, 1), which fills it in.

### 4. Bricks and paddle - `GL_QUADS` (lab 4) and `glTranslatef` (lab 7)

`drawQuad()` is the four vertices of a `GL_QUADS` from the primitives lab, turned into a function so the 24 bricks and the paddle can all call it:

```cpp
glBegin(GL_QUADS);
glVertex2f(x, y);
glVertex2f(x + w, y);
glVertex2f(x + w, y + h);
glVertex2f(x, y + h);
glEnd();
```

The bricks live in `bool brick[4][6]`; a brick that has been hit is set to `false` and simply not drawn. Each row gets its own colour, so the wall reads top to bottom as four bands.

The paddle uses the transformation lab: `glTranslatef` moves the origin to the paddle, then the quad is drawn at `(0, 0)`, and `glPushMatrix()`/`glPopMatrix()` put the origin back before the ball is drawn.

### 5. Movement - the timer, 60 times a second, lab 9

There is no `while` loop in the program; freeglut owns the loop. `TimerFunction()` runs 60 times a second and asks to be called again at the end:

```cpp
glutPostRedisplay();
glutTimerFunc(1000 / 60, TimerFunction, 0);
```

Each call moves the paddle if a key is held, moves the ball and reflects it off the walls, the paddle and the bricks, then asks for a redraw. `display()` draws the current state and swaps the buffers. Separating "move" from "draw" is what keeps the speed the same on a fast and a slow machine: the game advances one step per timer tick, not per redraw.

### 6. Keyboard

This part is not in the lab files, so it is written in the same style as the rest:

- `keyboard()` for ordinary keys: Space starts the ball, Esc exits.
- `specialKeyboard()` fires when an arrow key goes down and sets `leftKey`/`rightKey` to `true`.
- `specialKeyboardUp()` fires when it comes back up and clears them.

The paddle then moves a little on every timer tick while the flag is set, which is why holding the key slides it smoothly instead of making it jump one step. `glutIgnoreKeyRepeat(1)` stops the operating system's key repeat from firing the callbacks again and again.

### 7. Game rules

All of it is in `TimerFunction()`:

- **Walls:** if the ball's edge passes the border, put it back and flip the matching velocity.
- **Paddle:** only when the ball is coming down and its edge is inside the paddle's rectangle. The new horizontal speed is `(ballX - paddleX) / 20.0`, so an off-centre hit sends the ball away at an angle and a centre hit sends it straight up.
- **Bricks:** the first brick whose rectangle overlaps the ball is destroyed and `velY` flips. The loops are exited with `r = ROWS; break;` so only one brick breaks per frame.
- **Losing the ball:** below the paddle, `resetBall()` puts it back on the paddle and waits for Space again.
- **Winning:** when `bricksLeft()` finds nothing left, the wall and the ball are both reset.

## Build it yourself

You need a C++ compiler, OpenGL and freeglut. On Windows the easiest route is Visual Studio with freeglut via NuGet; on Linux, `sudo apt install freeglut3-dev` and then:

```bash
g++ src/breakout.cpp -o breakout -lGL -lGLU -lglut
```

Full instructions for both, plus the exact cross-compile command used for the Windows build here, are in [BUILD.md](BUILD.md).

## Project structure

```
pixel-breakout/
├── src/
│   └── breakout.cpp        the whole game, one file
├── screenshots/
│   ├── gameplay.gif        a full game, start to finish
│   ├── start.png
│   ├── play.png
│   └── bricks.png
├── release/
│   └── pixel-breakout-windows-x64.zip
├── CODE-GUIDE.md           the code explained section by section, with its lab
├── BUILD.md                how to compile it, Windows and Linux
└── README.md
```

## Notes

- The Windows build in the release was compiled with MinGW-w64 against freeglut 3.4.0. It was checked running under Wine on Linux: the window opens, the paddle moves with the arrow keys, the ball launches with Space and bricks break. It has not yet been run on a physical Windows machine, so if it does not start for you, please open an issue.
- `libfreeglut.dll` ships under freeglut's MIT/X11 licence; the licence text is inside the zip.
- Everything is drawn every frame from scratch. There are no textures and no image files, which is why the whole game fits in 300 KB.

## Pixel Team

A Computer Graphics course project by **Pixel Team**.
