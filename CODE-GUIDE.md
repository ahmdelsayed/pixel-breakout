# How this code is built, section by section

This file explains `breakout.cpp` the same way the lab files are written, and says which lab each part comes from.

The lab files all follow one shape:

- the variables are declared at the top of the file
- one function per job
- `init()` sets the clear colour and the coordinates
- `display()` clears the window and draws
- `main()` calls GLUT in a fixed order

`breakout.cpp` keeps that shape. Nothing is inside a class, there is no library for the game logic, and the names are the same kind of names the labs use.

| Part of the game | Function in `breakout.cpp` | Comes from |
| --- | --- | --- |
| The filled bricks and the paddle | `drawQuad()` | Lab 4 - OpenGL primitives (`GL_QUADS`) |
| The border around the field | `drawLineDDA()` | Lab 5 - DDA line generation |
| The ball | `midPointCircleAlgo()` and `plot()` | Lab 6 - midpoint circle algorithm |
| Moving the paddle into place | `glTranslatef` in `display()` | Lab 7 - transformation |
| The animation, 60 frames a second | `TimerFunction()` and `glutSwapBuffers()` | Lab 9 - animation |
| The keyboard | `keyboard()`, `specialKeyboard()`, `specialKeyboardUp()` | Not in the lab files |
| The game rules | `TimerFunction()`, `resetBall()`, `resetBricks()`, `bricksLeft()` | Not in a lab |

---

## Lab 4 - OpenGL primitives (`GL_QUADS`)

**In the lab file** `lab4.txt` the last part of `display()` draws one rectangle:

```cpp
//QUADS
glColor3f(0.0, 1.0, 1.0);
glBegin(GL_QUADS);
glVertex2f(0.5, 0.5);
glVertex2f(0.9, 0.5);
glVertex2f(0.9, 0.0);
glVertex2f(0.5, 0.0);
glEnd();
```

**In the game** the same four vertices are inside a function, so it can be called 25 times instead of being written 25 times:

```cpp
void drawQuad(float x, float y, float w, float h) {
	glBegin(GL_QUADS);
	glVertex2f(x, y);
	glVertex2f(x + w, y);
	glVertex2f(x + w, y + h);
	glVertex2f(x, y + h);
	glEnd();
}
```

Every brick calls `drawQuad()`, and so does the paddle. The only change from the lab is that the four corners are worked out from `x`, `y`, `w` and `h` instead of being typed as numbers.

The colour is set before each row of bricks with `glColor3f()`, exactly like the lab sets the colour before drawing.

---

## Lab 5 - DDA line generation

**In the lab file** `lab5.txt` the whole drawing is `displayDDA()`: it works out `dx`, `dy`, `step`, `inx`, `iny`, then walks from the first point to the second with a loop and `glVertex2f`.

**In the game** the same steps are in `drawLineDDA()`, with the two points passed as parameters:

```cpp
void drawLineDDA(float x1, float y1, float x2, float y2) {
	float dx, dy, xx, yy, step, inx, iny;
	dx = x2 - x1;
	dy = y2 - y1;
	if (abs(dx) > abs(dy)) {
		step = abs(dx);
	}
	else
	{
		step = abs(dy);
	}
	inx = dx / step;
	iny = dy / step;
	...
```

The border is four calls to it:

```cpp
drawLineDDA(WALL, WALL, WIN_W - WALL, WALL);
drawLineDDA(WIN_W - WALL, WALL, WIN_W - WALL, WIN_H - WALL);
drawLineDDA(WIN_W - WALL, WIN_H - WALL, WALL, WIN_H - WALL);
drawLineDDA(WALL, WIN_H - WALL, WALL, WALL);
```

The lab file asks for the two points with `cin >>`; the game does not need to ask, because the four corners of the field are known, so the values go straight in as arguments.

The lab slides also cover Bresenham's line generation. The code uses DDA because that is what `lab5.txt` writes out in full.

---

## Lab 6 - midpoint circle algorithm

**In the lab file** `midpoint-circle.txt` there are two functions: `plot(x, y)` draws one point after adding the centre, and `midPointCircleAlgo()` starts at the top of the circle, keeps a `decision` variable, and draws the eight symmetric points until `x` is smaller than `y`.

**In the game** `plot()` adds the ball position instead of a fixed centre, and the algorithm is the same:

```cpp
void plot(int x, int y) {
	glVertex2i((int)ballX + x, (int)ballY + y);
}
```

```cpp
void midPointCircleAlgo(int r) {
	int x = r;
	int y = 0;
	float decision = 5 / 4 - r;
	...
	while (x >= y)
	{
		y++;
		if (decision > 0)
		{
			x--;
			decision = decision + 2 * y - 2 * x + 1;
		}
		else
		{
			decision = decision + 2 * y + 1;
		}
		plot(x, y);
		...
```

The lab draws one circle. The game draws four circles one inside the other, which makes the ball look filled:

```cpp
for (int r = (int)BALL_R; r > 0; r -= 3) {
	midPointCircleAlgo(r);
}
```

The `glBegin(GL_POINTS)` and `glPointSize()` are in the same place they are in the lab: around the drawing of the points.

The lab folder also has Bresenham's circle (`circleBres()` in `Bresenham's circle.txt`). The game does not use it, because the ball only needs one circle routine.

---

## Lab 7 - transformation

**In the lab file** `1 transformation.txt` a square is drawn after `glRotatef(30, 0.0, 0.0, 1.0)`, so the square comes out turned.

**In the game** the same idea is used to move the paddle instead of turning it:

```cpp
glPushMatrix();
glTranslatef(paddleX - PADDLE_W / 2, PADDLE_Y, 0.0);
drawQuad(0.0, 0.0, PADDLE_W, PADDLE_H);
glPopMatrix();
```

`glTranslatef` moves the origin to the bottom-left corner of the paddle, so the quad can always be drawn at `(0, 0)`. `glPushMatrix()` and `glPopMatrix()` put the origin back afterwards, so the ball is not moved by the same translation. The lab file does not use push and pop because it draws one shape and finishes; a game draws many shapes in one frame, so it needs them.

---

## Lab 9 - animation: the timer and the double buffer

**In the lab file** `example1.txt` the moving square is built from four things:

```cpp
glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);   //two buffers
...
glutTimerFunc(1000 / 60, TimerFunction, 0);    //60 times a second
...
glutPostRedisplay();                           //ask for a redraw
glutTimerFunc(1000 / 60, TimerFunction, 0);    //ask again
...
glutSwapBuffers();                             //show the new frame
```

**In the game** all four are the same:

- `glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB)` is in `main()`
- `TimerFunction(int value)` has the same name and the same signature
- it ends with `glutPostRedisplay()` and `glutTimerFunc(1000 / 60, TimerFunction, 0)`
- `display()` ends with `glutSwapBuffers()`

The lab uses a `switch (state)` to decide which way the square moves. The game does not need the switch: it moves the paddle while a key is held, then moves the ball and checks the walls, the paddle and the bricks. The idea is the same - the timer changes the positions, then asks for a redraw.

`init()` is written like the lab's: clear colour, then `glMatrixMode(GL_PROJECTION)`, `glLoadIdentity()`, `gluOrtho2D(...)`, `glMatrixMode(GL_MODELVIEW)`, `glLoadIdentity()`.

---

## The keyboard

The lab files that come with the section do not have a keyboard example, so this part is written in the same style but it is not from a lab:

```cpp
glutKeyboardFunc(keyboard);        //Space and Esc
glutSpecialFunc(specialKeyboard);  //arrow key down
glutSpecialUpFunc(specialKeyboardUp); //arrow key up
glutIgnoreKeyRepeat(1);
```

`specialKeyboard()` sets `leftKey` or `rightKey` to `true`, `specialKeyboardUp()` sets it back to `false`, and the timer moves the paddle while the flag is true. That is why holding the arrow key slides the paddle smoothly instead of jumping one step.

---

## The game rules

These are not from a lab. They live in `TimerFunction()`, because that is the function that already runs 60 times a second:

- `resetBricks()` fills the `brick[4][6]` array with `true`; a brick that is hit becomes `false` and is not drawn.
- `resetBall()` puts the ball back on the paddle and stops it until Space is pressed again.
- `bricksLeft()` returns `false` when the wall is empty, and then a new wall is made.
- the collision checks are simple rectangle tests: the ball is a circle of radius `BALL_R`, so it is tested as a square of side `2 * BALL_R` against the brick, the paddle and the walls.

---

## `main()`

The order of the calls is the same order the labs use:

```cpp
glutInit(&argc, argv);
glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
glutInitWindowPosition(100, 100);
glutInitWindowSize(WIN_W, WIN_H);
glutCreateWindow("Breakout");
init();
resetBricks();
resetBall();
glutDisplayFunc(display);
glutReshapeFunc(reshape);
glutKeyboardFunc(keyboard);
glutSpecialFunc(specialKeyboard);
glutSpecialUpFunc(specialKeyboardUp);
glutIgnoreKeyRepeat(1);
glutTimerFunc(1000 / 60, TimerFunction, 0);
glutMainLoop();
return 0;
```

`init()` comes before `glutDisplayFunc()` exactly as in `lab4.txt` and `example1.txt`. The two `reset` calls are the only additions: they fill the brick array and put the ball on the paddle before the first frame is drawn.
