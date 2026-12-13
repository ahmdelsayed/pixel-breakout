//Breakout game
//the drawing comes from the labs:
//lab 4  GL_QUADS
//lab 5  DDA line
//lab 6  midpoint circle
//lab 7  glTranslatef
//lab 9  timer and double buffer

#include <GL/freeglut.h>
#include <cmath>

//window
int WIN_W = 800;
int WIN_H = 600;
int WALL = 20;                 //border width

//bricks
int ROWS = 4;
int COLS = 6;
float BRICK_W = 112.0;
float BRICK_H = 26.0;
float BRICK_GAP = 6.0;
float BRICK_LEFT = 60.0;       //x of the first column
float BRICK_TOP = 530.0;       //y of the first row

bool brick[4][6];

//paddle
float PADDLE_W = 110.0;
float PADDLE_H = 14.0;
float PADDLE_Y = 40.0;
float PADDLE_SPEED = 8.0;      //pixels on every timer step

float paddleX = 400.0;         //centre of the paddle

//keys
bool leftKey = false;
bool rightKey = false;

//ball
float BALL_R = 10.0;

float ballX = 400.0;
float ballY = 64.0;
float velX = 4.0;
float velY = 5.0;
bool moving = false;           //true after Space

//DDA line generation - lab 5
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

	xx = x1;
	yy = y1;

	glBegin(GL_POINTS);
	glVertex2f(xx, yy);

	for (int i = 0; i < step; i++) {
		xx += inx;
		yy += iny;

		glVertex2f(xx, yy);
	}

	glEnd();
}

//one point of the circle, moved to the ball position - lab 6
void plot(int x, int y) {
	glVertex2i((int)ballX + x, (int)ballY + y);
}

//midpoint circle algorithm - lab 6
void midPointCircleAlgo(int r) {
	int x = r;
	int y = 0;
	float decision = 5 / 4 - r;

	glBegin(GL_POINTS);
	plot(x, y);
	plot(x, -y);
	plot(-x, y);
	plot(-x, -y);
	plot(y, x);
	plot(-y, x);
	plot(y, -x);
	plot(-y, -x);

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
		plot(x, -y);
		plot(-x, y);
		plot(-x, -y);
		plot(y, x);
		plot(-y, x);
		plot(y, -x);
		plot(-y, -x);
	}

	glEnd();
}

//filled rectangle - lab 4
void drawQuad(float x, float y, float w, float h) {
	glBegin(GL_QUADS);
	glVertex2f(x, y);
	glVertex2f(x + w, y);
	glVertex2f(x + w, y + h);
	glVertex2f(x, y + h);
	glEnd();
}

void resetBricks() {
	for (int r = 0; r < ROWS; r++) {
		for (int c = 0; c < COLS; c++) {
			brick[r][c] = true;
		}
	}
}

void resetBall() {
	moving = false;
	ballX = paddleX;
	ballY = PADDLE_Y + PADDLE_H + BALL_R;
	velX = 4.0;
	velY = 5.0;
}

bool bricksLeft() {
	for (int r = 0; r < ROWS; r++) {
		for (int c = 0; c < COLS; c++) {
			if (brick[r][c]) {
				return true;
			}
		}
	}
	return false;
}

void init() {
	//clear color of the window - lab 4
	glClearColor(0.05, 0.08, 0.14, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);
	//reset coordinate system - lab 9
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, WIN_W, 0, WIN_H);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void display() {
	//clear the window with current clearing color - lab 9
	glClear(GL_COLOR_BUFFER_BIT);

	//border - lab 5 (DDA)
	glColor3f(0.29, 0.37, 0.49);
	glPointSize(2);
	drawLineDDA(WALL, WALL, WIN_W - WALL, WALL);
	drawLineDDA(WIN_W - WALL, WALL, WIN_W - WALL, WIN_H - WALL);
	drawLineDDA(WIN_W - WALL, WIN_H - WALL, WALL, WIN_H - WALL);
	drawLineDDA(WALL, WIN_H - WALL, WALL, WALL);

	//bricks - lab 4 (GL_QUADS)
	for (int r = 0; r < ROWS; r++) {
		if (r == 0) {
			glColor3f(0.39, 0.41, 0.85);
		}
		if (r == 1) {
			glColor3f(0.43, 0.58, 0.95);
		}
		if (r == 2) {
			glColor3f(0.35, 0.74, 0.91);
		}
		if (r == 3) {
			glColor3f(0.39, 0.87, 0.78);
		}

		float y = BRICK_TOP - r * (BRICK_H + BRICK_GAP);
		for (int c = 0; c < COLS; c++) {
			if (brick[r][c] == false) {
				continue;
			}
			float x = BRICK_LEFT + c * (BRICK_W + BRICK_GAP);
			drawQuad(x, y - BRICK_H, BRICK_W, BRICK_H);
		}
	}

	//paddle - lab 7 (glTranslatef) and lab 4 (GL_QUADS)
	glColor3f(0.86, 0.93, 1.0);
	glPushMatrix();
	glTranslatef(paddleX - PADDLE_W / 2, PADDLE_Y, 0.0);
	drawQuad(0.0, 0.0, PADDLE_W, PADDLE_H);
	glPopMatrix();

	//ball - lab 6 (midpoint circle), a few circles one inside the other
	glColor3f(0.96, 0.98, 1.0);
	glPointSize(3);
	for (int r = (int)BALL_R; r > 0; r -= 3) {
		midPointCircleAlgo(r);
	}

	//show the frame we just drew - lab 9 (double buffer)
	glutSwapBuffers();
}

//called by GLUT library when the timer fires - lab 9
void TimerFunction(int value) {
	//paddle moves while a key is held
	if (leftKey) {
		paddleX -= PADDLE_SPEED;
	}
	if (rightKey) {
		paddleX += PADDLE_SPEED;
	}

	//keep the paddle inside the border
	if (paddleX - PADDLE_W / 2 < WALL) {
		paddleX = WALL + PADDLE_W / 2;
	}
	if (paddleX + PADDLE_W / 2 > WIN_W - WALL) {
		paddleX = WIN_W - WALL - PADDLE_W / 2;
	}

	if (moving == false) {
		//ball waits on the paddle
		ballX = paddleX;
		ballY = PADDLE_Y + PADDLE_H + BALL_R;
	}
	else {
		ballX += velX;
		ballY += velY;

		//left and right wall
		if (ballX - BALL_R < WALL) {
			ballX = WALL + BALL_R;
			velX = -velX;
		}
		if (ballX + BALL_R > WIN_W - WALL) {
			ballX = WIN_W - WALL - BALL_R;
			velX = -velX;
		}

		//top wall
		if (ballY + BALL_R > WIN_H - WALL) {
			ballY = WIN_H - WALL - BALL_R;
			velY = -velY;
		}

		//paddle
		if (velY < 0 &&
			ballY - BALL_R <= PADDLE_Y + PADDLE_H &&
			ballY - BALL_R > PADDLE_Y - 10 &&
			ballX > paddleX - PADDLE_W / 2 - BALL_R &&
			ballX < paddleX + PADDLE_W / 2 + BALL_R) {

			ballY = PADDLE_Y + PADDLE_H + BALL_R;
			velY = -velY;
			velX = (ballX - paddleX) / 20.0;      //hit away from the centre -> angle
			if (velX == 0.0) {
				velX = 1.0;
			}
		}

		//bricks
		for (int r = 0; r < ROWS; r++) {
			for (int c = 0; c < COLS; c++) {
				if (brick[r][c] == false) {
					continue;
				}

				float x = BRICK_LEFT + c * (BRICK_W + BRICK_GAP);
				float y = BRICK_TOP - r * (BRICK_H + BRICK_GAP) - BRICK_H;

				if (ballX + BALL_R > x && ballX - BALL_R < x + BRICK_W &&
					ballY + BALL_R > y && ballY - BALL_R < y + BRICK_H) {
					brick[r][c] = false;
					velY = -velY;
					r = ROWS;      //leave both loops, one brick per frame
					break;
				}
			}
		}

		//ball fell under the paddle
		if (ballY - BALL_R < 0) {
			resetBall();
		}

		//all bricks gone -> new wall
		if (bricksLeft() == false) {
			resetBricks();
			resetBall();
		}
	}

	//redraw the scene with the new coordinates - lab 9
	glutPostRedisplay();
	glutTimerFunc(1000 / 60, TimerFunction, 0);
}

//keyboard is not in the lab files, it is written the same way
void keyboard(unsigned char key, int x, int y) {
	if (key == ' ' && moving == false) {
		moving = true;
	}
	if (key == 27) {
		exit(0);
	}
}

void specialKeyboard(int key, int x, int y) {
	if (key == GLUT_KEY_LEFT) {
		leftKey = true;
	}
	if (key == GLUT_KEY_RIGHT) {
		rightKey = true;
	}
}

void specialKeyboardUp(int key, int x, int y) {
	if (key == GLUT_KEY_LEFT) {
		leftKey = false;
	}
	if (key == GLUT_KEY_RIGHT) {
		rightKey = false;
	}
}

//called when the window changes size - lab 9
void reshape(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, WIN_W, 0, WIN_H);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

int main(int argc, char* argv[]) {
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
}
