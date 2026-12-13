#include <GL/freeglut.h>
#include <stdlib.h>

const int WIN_W = 800;
const int WIN_H = 600;
const int WALL  = 20;          // width of the border drawn around the field

// bricks
const int   ROWS      = 4;
const int   COLS      = 6;
const float BRICK_W   = 112.0f;
const float BRICK_H   = 26.0f;
const float BRICK_GAP = 6.0f;
const float BRICK_LEFT = 60.0f;   // x of the left edge of the first column
const float BRICK_TOP  = 530.0f;  // y of the top edge of the first row

bool brick[ROWS][COLS];

// paddle
const float PADDLE_W     = 110.0f;
const float PADDLE_H     = 14.0f;
const float PADDLE_Y     = 40.0f;
const float PADDLE_SPEED = 8.0f;   // pixels moved on every timer step

float paddleX = WIN_W / 2.0f;      // centre of the paddle

bool leftKey = false;
bool rightKey = false;

// ball
const float BALL_R = 10.0f;

float ballX  = WIN_W / 2.0f;
float ballY  = PADDLE_Y + PADDLE_H + BALL_R;
float velX   = 4.0f;
float velY   = 5.0f;
bool  moving = false;              // true after Space is pressed

// Bresenham line
void drawLine(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    glBegin(GL_POINTS);
    while (true) {
        glVertex2i(x1, y1);
        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 <  dx) { err += dx; y1 += sy; }
    }
    glEnd();
}

// Midpoint circle
void drawCircle(int cx, int cy, int r)
{
    int x = r;
    int y = 0;
    int err = 1 - r;

    glBegin(GL_POINTS);
    while (x >= y) {
        glVertex2i(cx + x, cy + y);
        glVertex2i(cx + y, cy + x);
        glVertex2i(cx - y, cy + x);
        glVertex2i(cx - x, cy + y);
        glVertex2i(cx - x, cy - y);
        glVertex2i(cx - y, cy - x);
        glVertex2i(cx + y, cy - x);
        glVertex2i(cx + x, cy - y);

        y++;
        if (err < 0) {
            err += 2 * y + 1;
        } else {
            x--;
            err += 2 * (y - x) + 1;
        }
    }
    glEnd();
}

// Filled rectangle
void drawRect(float x, float y, float w, float h)
{
    glBegin(GL_QUADS);
    glVertex2f(x,     y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x,     y + h);
    glEnd();
}

// Game state helpers
void resetBricks()
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            brick[r][c] = true;
}

void resetBall()
{
    moving = false;
    ballX = paddleX;
    ballY = PADDLE_Y + PADDLE_H + BALL_R;
    velX = 4.0f;
    velY = 5.0f;
}

bool bricksLeft()
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (brick[r][c]) return true;
    return false;
}

// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // border
    glColor3f(0.29f, 0.37f, 0.49f);
    glPointSize(2.0f);
    drawLine(WALL, WALL, WIN_W - WALL, WALL);
    drawLine(WIN_W - WALL, WALL, WIN_W - WALL, WIN_H - WALL);
    drawLine(WIN_W - WALL, WIN_H - WALL, WALL, WIN_H - WALL);
    drawLine(WALL, WIN_H - WALL, WALL, WALL);

    // bricks, one colour per row
    for (int r = 0; r < ROWS; r++) {
        if (r == 0) glColor3f(0.39f, 0.41f, 0.85f);
        if (r == 1) glColor3f(0.43f, 0.58f, 0.95f);
        if (r == 2) glColor3f(0.35f, 0.74f, 0.91f);
        if (r == 3) glColor3f(0.39f, 0.87f, 0.78f);

        float y = BRICK_TOP - r * (BRICK_H + BRICK_GAP);
        for (int c = 0; c < COLS; c++) {
            if (!brick[r][c]) continue;
            float x = BRICK_LEFT + c * (BRICK_W + BRICK_GAP);
            drawRect(x, y - BRICK_H, BRICK_W, BRICK_H);
        }
    }

    // paddle
    glColor3f(0.86f, 0.93f, 1.0f);
    drawRect(paddleX - PADDLE_W / 2.0f, PADDLE_Y, PADDLE_W, PADDLE_H);

    // ball: a few midpoint circles, one inside the other, so it looks filled
    glColor3f(0.96f, 0.98f, 1.0f);
    glPointSize(3.0f);
    for (int r = (int)BALL_R; r > 0; r -= 3)
        drawCircle((int)ballX, (int)ballY, r);

    glutSwapBuffers();
}

// Animation
void TimerFunction(int)
{
    // paddle: moves a little on every step while the key is held
    if (leftKey) paddleX -= PADDLE_SPEED;
    if (rightKey) paddleX += PADDLE_SPEED;

    // keep the paddle inside the border
    if (paddleX - PADDLE_W / 2.0f < WALL)
        paddleX = WALL + PADDLE_W / 2.0f;
    if (paddleX + PADDLE_W / 2.0f > WIN_W - WALL)
        paddleX = WIN_W - WALL - PADDLE_W / 2.0f;

    if (!moving) {
        ballX = paddleX;
        ballY = PADDLE_Y + PADDLE_H + BALL_R;
    } else {
        ballX += velX;
        ballY += velY;

        // left and right walls
        if (ballX - BALL_R < WALL) {
            ballX = WALL + BALL_R;
            velX = -velX;
        }
        if (ballX + BALL_R > WIN_W - WALL) {
            ballX = WIN_W - WALL - BALL_R;
            velX = -velX;
        }

        // top wall
        if (ballY + BALL_R > WIN_H - WALL) {
            ballY = WIN_H - WALL - BALL_R;
            velY = -velY;
        }

        // paddle
        if (velY < 0 &&
            ballY - BALL_R <= PADDLE_Y + PADDLE_H &&
            ballY - BALL_R >  PADDLE_Y - 10 &&
            ballX > paddleX - PADDLE_W / 2.0f - BALL_R &&
            ballX < paddleX + PADDLE_W / 2.0f + BALL_R) {

            ballY = PADDLE_Y + PADDLE_H + BALL_R;
            velY = -velY;
            velX = (ballX - paddleX) / 20.0f;   // hit off centre -> angled shot
            if (velX == 0.0f) velX = 1.0f;
        }

        // bricks
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (!brick[r][c]) continue;

                float x = BRICK_LEFT + c * (BRICK_W + BRICK_GAP);
                float y = BRICK_TOP - r * (BRICK_H + BRICK_GAP) - BRICK_H;

                if (ballX + BALL_R > x && ballX - BALL_R < x + BRICK_W &&
                    ballY + BALL_R > y && ballY - BALL_R < y + BRICK_H) {
                    brick[r][c] = false;
                    velY = -velY;
                    r = ROWS;   // leave both loops: one brick per frame
                    break;
                }
            }
        }

        // ball fell below the paddle
        if (ballY - BALL_R < 0) {
            resetBall();
        }

        // all bricks gone -> start a new wall
        if (!bricksLeft()) {
            resetBricks();
            resetBall();
        }
    }

    glutPostRedisplay();
    glutTimerFunc(1000 / 60, TimerFunction, 0);
}

// Keyboard
void keyboard(unsigned char key, int, int)
{
    if (key == ' ' && !moving) {
        moving = true;
    }
    if (key == 27) {          // Esc
        exit(0);
    }
}

// GLUT special-key callbacks for the arrow keys.
void specialKeyboard(int key, int, int)
{
    if (key == GLUT_KEY_LEFT)  leftKey  = true;
    if (key == GLUT_KEY_RIGHT) rightKey = true;
}

void specialKeyboardUp(int key, int, int)
{
    if (key == GLUT_KEY_LEFT)  leftKey  = false;
    if (key == GLUT_KEY_RIGHT) rightKey = false;
}

// Window
void reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_W, 0, WIN_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void init()
{
    glClearColor(0.05f, 0.08f, 0.14f, 1.0f);
    reshape(WIN_W, WIN_H);
    resetBricks();
    resetBall();
}

int main(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Breakout");
    init();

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
