# Pixel Breakout

**Breakout written from scratch in C++ and OpenGL.** No game engine, no sprites, no images. The border is drawn one pixel at a time with Bresenham's line algorithm, the ball is a midpoint circle, the bricks are plain `GL_QUADS`, and a 60 FPS timer moves everything.

[![Download for Windows](https://img.shields.io/badge/⬇%20Download%20for%20Windows-64--bit-2ea44f?style=for-the-badge&logo=windows&logoColor=white)](https://github.com/ahmdelsayed/pixel-breakout/releases/latest)
[![Source](https://img.shields.io/badge/View-breakout.cpp-1f6feb?style=for-the-badge&logo=cplusplus&logoColor=white)](breakout.cpp)

![C++](https://img.shields.io/badge/language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![OpenGL](https://img.shields.io/badge/graphics-OpenGL-5586A4?style=flat-square&logo=opengl&logoColor=white)
![freeglut](https://img.shields.io/badge/toolkit-freeglut%203.4-4B8BBE?style=flat-square)
![Windows](https://img.shields.io/badge/build-Windows%20x64-0078D6?style=flat-square&logo=windows&logoColor=white)

![Gameplay](gameplay.gif)

## What it is

A single-window Breakout: a paddle at the bottom, a wall of 24 bricks at the top, and one ball. Break every brick and a fresh wall appears. Miss the ball and it goes back on the paddle, ready to launch again.

The whole game is one file, [breakout.cpp](breakout.cpp), just over 300 lines. Everything you see on screen is drawn with OpenGL primitives, so the game teaches the rasterisation algorithms from the course by using them for real: the walls are a line algorithm, the ball is a circle algorithm, and the bricks and paddle are quads.

## Download and play

**[⬇ Download Pixel Breakout for Windows (64-bit)](https://github.com/ahmdelsayed/pixel-breakout/releases/latest)** — one zip, about 430 KB.

1. Unzip it anywhere.
2. Double-click `Breakout.exe`.
3. Play.

There is nothing to install: the zip carries the game and the one library it needs (`libfreeglut.dll`), and they have to stay in the same folder. If Windows shows "Windows protected your PC", click **More info → Run anyway**; the exe is not code-signed.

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
| ![Start](screenshot-start.png) | ![Playing](screenshot-play.png) |

![After a brick is broken](screenshot-gameplay.png)

## How the code works

The file is organised the same way the course was: one small function per algorithm, then the game logic on top of them.

### 1. Opening the window — freeglut, double buffering

`main()` hands everything to freeglut:

```cpp
glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
glutInitWindowSize(WIN_W, WIN_H);
glutCreateWindow("Breakout");
```

`GLUT_DOUBLE` gives the window two buffers. The game draws a whole frame into the back buffer and `glutSwapBuffers()` shows it in one go, so you never see half a frame. `reshape()` sets up an orthographic projection with `gluOrtho2D(0, 800, 0, 600)`, which means the game can talk in pixels: `(0, 0)` is the bottom-left corner of the window and `(800, 600)` is the top-right, no matter how big the window is.

### 2. The border — Bresenham's line algorithm

*Course topic: line rasterisation (Bresenham, and DDA from the same lab).*

`drawLine()` is Bresenham's integer line algorithm: it keeps an error term and decides, pixel by pixel, whether to step in x, in y, or both. No floating point, no gaps. The border is four calls to it:

```cpp
drawLine(WALL, WALL, WIN_W - WALL, WALL);
drawLine(WIN_W - WALL, WALL, WIN_W - WALL, WIN_H - WALL);
...
```

Each point goes out inside one `glBegin(GL_POINTS)` block with `glPointSize(2.0f)`, so the lines are thick enough to see. The same lab covered DDA, which does the same job with floats and a division per step; Bresenham is used here because it needs no division and every point is guaranteed to land on a pixel.

### 3. The ball — midpoint circle algorithm

*Course topic: circle rasterisation (midpoint algorithm).*

`drawCircle()` is the midpoint circle algorithm. Instead of computing `sin` and `cos` for every degree, it starts at the top of the circle, tracks a decision variable `err`, and draws eight symmetric points per step:

```cpp
glVertex2i(cx + x, cy + y);   glVertex2i(cx + y, cy + x);
glVertex2i(cx - y, cy + x);   glVertex2i(cx - x, cy + y);
...
```

Because it draws all eight octants at once, one loop produces the whole circle. The ball is a few of these circles drawn one inside the other (radius 10, 7, 4, 1), which fills it in:

```cpp
for (int r = (int)BALL_R; r > 0; r -= 3)
    drawCircle((int)ballX, (int)ballY, r);
```

### 4. Bricks and paddle — `GL_QUADS`

*Course topic: OpenGL primitives.*

`drawRect()` is four vertices in `GL_QUADS`, one filled rectangle. Everything solid in the game uses it: the 24 bricks and the paddle.

```cpp
glBegin(GL_QUADS);
glVertex2f(x,     y);
glVertex2f(x + w, y);
glVertex2f(x + w, y + h);
glVertex2f(x,     y + h);
glEnd();
```

The bricks are a 4 × 6 grid stored in `bool brick[ROWS][COLS]`; a brick that has been hit is set to `false` and simply not drawn. Each row gets its own colour, so the wall reads top to bottom as four bands.

### 5. Movement — the timer, at 60 frames per second

*Course topic: animation with a GLUT timer.*

There is no `while` loop in the program; freeglut owns the loop. `TimerFunction()` runs 60 times a second and asks to be called again at the end:

```cpp
glutTimerFunc(1000 / 60, TimerFunction, 0);
```

Each call does three things: moves the paddle if a key is held, moves the ball by `velX`/`velY` and reflects it off walls, paddle and bricks, then calls `glutPostRedisplay()` to ask for a redraw. `display()` draws the current state and swaps buffers. Separating "move" from "draw" is what keeps the speed the same on a fast and a slow machine: the game advances one step per timer tick, not per redraw.

### 6. Keyboard — callbacks, not polling

*Course topic: GLUT keyboard input.*

Three callbacks cover the controls:

- `keyboard()` for ordinary keys: Space starts the ball, Esc exits.
- `specialKeyboard()` fires when an arrow key goes **down** and sets `leftKey`/`rightKey` to `true`.
- `specialKeyboardUp()` fires when it comes back **up** and clears them.

The paddle then moves a little on every timer tick while the flag is set, which is why holding the key slides it smoothly instead of making it jump one step. `glutIgnoreKeyRepeat(1)` stops the operating system's key-repeat from firing the callbacks again and again.

### 7. Game rules — collision and reset

All of it is in `TimerFunction()`:

- **Walls:** if the ball's edge passes the border, put it back and flip the matching velocity.
- **Paddle:** only when the ball is coming down and its edge is inside the paddle's rectangle. The new horizontal speed is `(ballX - paddleX) / 20.0f`, so an off-centre hit sends the ball away at an angle and a centre hit sends it straight up.
- **Bricks:** the first brick whose rectangle overlaps the ball is destroyed and `velY` flips. The loops are exited with `r = ROWS; break;` so only one brick breaks per frame, which stops one hit from wiping out a whole row.
- **Losing the ball:** below the paddle, `resetBall()` puts it back on the paddle and waits for Space again.
- **Winning:** when `bricksLeft()` finds nothing left, the wall and the ball are both reset.

## Build it yourself

You need a C++ compiler, OpenGL and freeglut. On Windows the easiest route is Visual Studio with freeglut via NuGet; on Linux, `sudo apt install freeglut3-dev` and then:

```bash
g++ breakout.cpp -o breakout -lGL -lGLU -lglut
```

Full instructions for both, plus the exact cross-compile command used for the Windows build here, are in [BUILD.md](BUILD.md).

## Project structure

```
pixel-breakout/
├── breakout.cpp        the whole game, one file
├── BUILD.md            how to compile it, Windows and Linux
├── README.md
├── gameplay.gif        the animation above
├── screenshot-start.png
├── screenshot-play.png
└── screenshot-gameplay.png
```

## Notes

- The Windows build in the release was compiled with MinGW-w64 against freeglut 3.4.0. It was checked running under Wine on Linux: the window opens, the paddle moves with the arrow keys, the ball launches with Space and bricks break. It has not yet been run on a physical Windows machine, so if it does not start for you, please open an issue.
- `libfreeglut.dll` ships under freeglut's MIT/X11 licence; the licence text is inside the zip.
- Everything is drawn every frame from scratch. There are no textures and no image files, which is why the whole game fits in 300 KB.

## Pixel Team

A Computer Graphics course project by **Pixel Team**.
