# How this code is built, block by block

`breakout.cpp` is one file, 236 lines, cut into eleven blocks. Each block does one job, and each one can be explained in a sentence. This file goes through them in the order they appear.

| # | Block | Functions |
| --- | --- | --- |
| 1 | Fixed settings | the constants |
| 2 | Game state | the variables that change |
| 3 | Helper functions | `rect()`, `brickX()`, `brickY()` |
| 4 | Reset functions | `resetBricks()`, `resetBall()` |
| 5 | Setup screen | `init()` |
| 6 | Draw everything | `display()` |
| 7 | Collision and counting | `hits()`, `bricksLeft()`, `hitBricks()` |
| 8 | Game loop | `timer()` |
| 9 | Keyboard controls | `keyDown()`, `specialDown()`, `specialUp()` |
| 10 | Window resize | `reshape()` |
| 11 | Main function | `main()` |

---

## 1. Fixed settings

Every number the game uses is a `const` at the top of the file: the window size, the wall thickness, the four brick rows and six columns, the brick size and the gap between bricks, where the first brick sits, the paddle's size, height and speed, and the ball's radius and starting speed.

**Why here.** A number that is written once and used everywhere can be changed in one place. Nothing further down the file contains a size or a speed of its own.

**One sentence.** Every number in the game is declared once at the top, and the rest of the file uses those names.

## 2. Game state

The values that change while the game runs: `bool brick[4][6]` (`true` = the brick is still there, `false` = it has been broken), the paddle's centre `paddleX`, the ball's centre `ballX` and `ballY`, its speed `velX` and `velY`, `moving` (false until Space is pressed), and `leftKey` / `rightKey` for the arrow keys.

**Why here.** These are read and written by several functions, so they are declared once, outside every function, where all of them can see them.

**One sentence.** The state is everything that changes while the game runs, and every function reads and writes it.

## 3. Helper functions

`rect()` draws a filled rectangle starting from its bottom-left corner, using four vertices inside `glBegin(GL_POLYGON)`.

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

`brickX(c)` returns the left edge of the brick in column `c`: `BRICK_LEFT + c * (BRICK_W + BRICK_GAP)`. `brickY(r)` returns the bottom edge of the brick in row `r`: `BRICK_TOP - r * (BRICK_H + BRICK_GAP) - BRICK_H`. The last `- BRICK_H` is there because `BRICK_TOP` is the top edge of the row while `rect()` takes the bottom edge.

**Why functions.** One drawing function is used for the bricks, the paddle and the ball, and the two position functions keep the brick arithmetic in one place instead of repeating it in the drawing loop and in the collision test.

**One sentence.** `rect()` draws any rectangle, and `brickX()` and `brickY()` turn a row and a column number into a position on screen.

## 4. Reset functions

`resetBricks()` walks the two loops and sets every cell to `true`. `resetBall()` sets `moving` to `false`, puts the ball in the middle of the paddle (`ballX = paddleX`) and just above it (`ballY = PADDLE_Y + PADDLE_H + BALL_R`), and puts the speed back to its starting values.

**Why.** Both of them are needed in more than one place: the bricks at the start and again when the wall is cleared, the ball at the start, when it is missed, and when a new round begins. A function keeps those resets identical every time.

**One sentence.** One function puts the bricks back, the other puts the ball back on the paddle with its starting speed.

## 5. Setup screen

`init()` runs once, before anything is drawn. `glClearColor` sets the dark blue background. `glMatrixMode(GL_PROJECTION)` with `glLoadIdentity()` and `gluOrtho2D(0, WIN_W, 0, WIN_H)` sets the coordinate system to pixels, with `(0, 0)` at the bottom-left corner. The last two lines put the drawing matrix back to its start.

**Why.** Without the orthographic setup, the numbers in the code would not mean pixels on the screen.

**One sentence.** `init()` sets the background colour and the coordinate system once, at the start.

## 6. Draw everything

`display()` is called by freeglut whenever the window needs to be drawn, and it draws the whole frame from the back to the front:

1. `glClear` wipes the previous frame.
2. The border is one `GL_LINE_LOOP` through the four corners, `WALL` pixels in from the window edge.
3. The bricks: a loop over the rows sets a colour for each row, then a loop over the columns draws every brick that is still `true` with `rect(brickX(c), brickY(r), BRICK_W, BRICK_H)`.
4. The paddle: `rect` from `paddleX - PADDLE_W / 2`, because `paddleX` is the centre and `rect` starts at the left edge.
5. The ball: a square of `2 * BALL_R` centred on `ballX` and `ballY`.
6. `glutSwapBuffers()` shows the finished frame.

**Why the order.** Whatever is drawn later covers what came before, so the paddle and the ball have to come after the bricks.

**One sentence.** `display()` clears the window and draws the border, the bricks, the paddle and the ball, then shows the frame.

## 7. Collision and counting

`hits(x, y, w, h)` answers one question: does the ball's square overlap this rectangle? It is four comparisons joined with `&&`: the ball's right edge is past the rectangle's left edge, its left edge is before the rectangle's right edge, its top edge is above the rectangle's bottom edge, and its bottom edge is below the rectangle's top edge.

`bricksLeft()` counts how many bricks are still `true`.

`hitBricks()` goes through every brick; the first one that exists and is hit by the ball is set to `false`, `velY` is flipped, and the function returns.

**Why the `return`.** It leaves the whole function, not just the inner loop, so exactly one brick breaks per frame and the ball's vertical speed flips once.

**One sentence.** Four comparisons decide whether the ball touches a rectangle, and the first brick it touches breaks.

## 8. Game loop

`timer()` is the game. freeglut calls it 60 times a second, and at the end it asks to be called again.

- The paddle moves by `PADDLE_SPEED` while `leftKey` or `rightKey` is set, then is pushed back inside the border if it has reached a wall.
- If `moving` is false the ball sits on the paddle and follows it.
- Otherwise the ball moves by `velX` and `velY`, and is reflected off the left wall, the right wall and the top wall.
- When the ball comes down onto the paddle, it is put back on top of it, `velY` is flipped, and `velX` becomes `(ballX - paddleX) / 20`: the further from the middle it lands, the wider the angle it leaves at.
- `hitBricks()` breaks a brick.
- A ball that falls below the floor goes back on the paddle; a wall with no bricks left is rebuilt.

**One sentence.** The timer moves, checks, corrects and asks for a redraw, sixty times a second.

## 9. Keyboard controls

`keyDown()` handles ordinary keys: Space sets `moving` to true, but only when the ball is not already moving. `specialDown()` sets `leftKey` or `rightKey` when an arrow key goes down, and `specialUp()` clears it when the key comes back up.

**Why the flags.** The key events happen once per press, but the timer runs sixty times a second and reads the flags, so holding a key moves the paddle smoothly instead of moving it one step.

**One sentence.** The keyboard only records which keys are held, and the timer does the moving.

## 10. Window resize

`reshape()` is called when the window changes size. `glViewport(0, 0, w, h)` makes the drawing area match the new window size.

**One sentence.** When the window is resized, the drawing area is resized with it.

## 11. Main function

`main()` starts freeglut, asks for a double-buffered RGB window of `WIN_W` by `WIN_H`, creates the window, runs `init()`, `resetBricks()` and `resetBall()`, registers the five callbacks (`display`, `keyDown`, `specialDown`, `specialUp`, `reshape`), starts the timer and enters `glutMainLoop()`.

**Why this order.** The three setup calls have to happen before the first frame is drawn, and every callback has to be registered before `glutMainLoop()` starts handing out events.

**One sentence.** `main()` sets everything up, connects the functions to their events, and hands control to the freeglut loop.
