# Pixel Breakout

**Breakout written from scratch in C++ and OpenGL.** No game engine, no sprites, no images: the whole game is one file of plain OpenGL calls. A closed line loop for the border, 24 coloured bricks, a paddle and a square ball, all moved by a timer that runs 60 times a second.

[![Source](https://img.shields.io/badge/View-breakout.cpp-1f6feb?style=for-the-badge&logo=cplusplus&logoColor=white)](src/breakout.cpp)

![C++](https://img.shields.io/badge/language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![OpenGL](https://img.shields.io/badge/graphics-OpenGL-5586A4?style=flat-square&logo=opengl&logoColor=white)
![freeglut](https://img.shields.io/badge/toolkit-freeglut-4B8BBE?style=flat-square)
![One file](https://img.shields.io/badge/source-one%20file-2ea44f?style=flat-square)

![A full game, played from the first launch to the last brick](screenshots/gameplay.gif)

## What it is

A single-window Breakout: a paddle at the bottom, a wall of 24 bricks at the top, and one ball. Break every brick and a fresh wall appears. Miss the ball and it goes back on the paddle, ready to launch again.

The whole game is one file, [breakout.cpp](src/breakout.cpp), 236 lines. It is cut into eleven blocks, and each block does one job, so any part of it can be explained in a sentence. [CODE-GUIDE.md](CODE-GUIDE.md) walks through all eleven.

## Build and play

The game needs a C++ compiler, OpenGL and freeglut. On Linux:

```bash
sudo apt install build-essential freeglut3-dev
g++ src/breakout.cpp -o breakout -lGL -lGLU -lglut
./breakout
```

On Windows, use Visual Studio with freeglut from NuGet; the steps are in [BUILD.md](BUILD.md).

There is no prebuilt binary in this repository. Build it from source with the commands above.

## Controls

| Key | What it does |
| --- | --- |
| ← / → | Slide the paddle. Hold the key and the paddle keeps moving. |
| Space | Launch the ball. |

Close the window to quit. The ball bounces off the side and top walls, breaks one brick per hit, and the angle it leaves the paddle at depends on where it lands: hit with the edge of the paddle and the ball goes off at an angle, hit with the middle and it goes almost straight up.

## Screenshots

| Ready to launch | Mid-game |
| --- | --- |
| ![Start](screenshots/start.png) | ![Playing](screenshots/play.png) |

## How the code works

The file is eleven blocks, in this order:

| # | Block | What it holds |
| --- | --- | --- |
| 1 | Fixed settings | every number in the game, in one place |
| 2 | Game state | the things that change while the game runs |
| 3 | Helper functions | `rect()`, `brickX()`, `brickY()` |
| 4 | Reset functions | `resetBricks()`, `resetBall()` |
| 5 | Setup screen | `init()` |
| 6 | Draw everything | `display()` |
| 7 | Collision and counting | `hits()`, `bricksLeft()`, `hitBricks()` |
| 8 | Game loop | `timer()` |
| 9 | Keyboard controls | `keyDown()`, `specialDown()`, `specialUp()` |
| 10 | Window resize | `reshape()` |
| 11 | Main function | `main()` |

### The numbers

Every size and speed is a `const` at the top: the window (800 by 600), the wall thickness (20), the four brick rows and six columns, the brick size and the gap between bricks, the paddle, and the ball. Nothing is hard-coded further down, so changing one number here changes the whole game.

### The state

`bool brick[4][6]` says which bricks are still there (`true`) and which are broken (`false`). `paddleX`, `ballX`, `ballY`, `velX`, `velY`, `moving`, `leftKey` and `rightKey` are the values that change while it plays.

### Drawing

`rect()` draws one filled rectangle from its bottom-left corner, and everything on screen uses it: the bricks, the paddle and the ball.

```cpp
void rect(float x, float y, float w, float h) {
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}
```

`display()` clears the window, draws the border as one closed line loop, then the bricks row by row with a colour per row, then the paddle and the ball, and finally swaps the buffers so the frame appears in one go.

### Collision

`hits()` is four comparisons: the ball's box overlaps the rectangle when the ball's right edge passes the rectangle's left edge, its left edge is before the rectangle's right edge, its top edge is above the rectangle's bottom edge, and its bottom edge is below the rectangle's top edge. `hitBricks()` uses it on every brick, breaks the first one it touches and flips `velY`.

### The game loop

There is no `while` loop in the program; freeglut owns the loop. `timer()` runs 60 times a second and asks to be called again at the end:

```cpp
glutPostRedisplay();
glutTimerFunc(1000 / 60, timer, 0);
```

Each call moves the paddle if a key is held, keeps it inside the border, moves the ball, reflects it off the walls, the paddle and the bricks, and resets the ball or the wall when the round ends. Separating "move" from "draw" is what keeps the speed the same on a fast and a slow machine: the game advances one step per timer tick, not per redraw.

### The keyboard

The key callbacks only record state: Space sets `moving`, the arrow keys set `leftKey` and `rightKey`. The paddle itself is moved by `timer()`, which is why holding a key slides it smoothly instead of making it jump one step.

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
├── CODE-GUIDE.md           the eleven blocks, one by one
├── BUILD.md                how to compile it, Windows and Linux
└── README.md
```

## Notes

- Everything is drawn every frame from scratch. There are no textures and no image files.
- Built and run with g++ and freeglut: the window opens at 800 by 600, the paddle slides and stops at both walls, Space launches the ball, bricks break one per hit, a missed ball comes back on the paddle, and the wall comes back when the last brick goes.

## Pixel Team

A Computer Graphics course project by **Pixel Team**.

- Ahmed Elsayed Ali
- Anas Abdelmoaty Ibrahim Omar
