#include <GL/glut.h> // Graphics and window library
#include <cmath>     // Math library

// ---------------------------------------------------------------- 1. Fixed Settings
const int WIN_W = 800;              // Window width
const int WIN_H = 600;              // Window height
const int WALL = 20;                // Border margin size

const int   ROWS = 4;               // Number of brick rows
const int   COLS = 6;               // Number of brick columns
const float BRICK_W = 112;          // Width of one brick
const float BRICK_H = 26;           // Height of one brick
const float BRICK_GAP = 6;          // Space between bricks
const float BRICK_LEFT = 60;        // Start X of the first column
const float BRICK_TOP = 530;        // Top Y of the first row

const float PADDLE_W = 110;         // Paddle width
const float PADDLE_H = 14;          // Paddle height
const float PADDLE_Y = 40;          // Paddle height from bottom
const float PADDLE_SPEED = 8;       // Paddle move speed

const float BALL_R = 10;            // Half of the ball size
const float START_VX = 4;           // Starting horizontal speed
const float START_VY = 5;           // Starting vertical speed

// ---------------------------------------------------------------- 2. Game State
bool brick[ROWS][COLS];             // true = brick exists, false = broken
float paddleX = 400;                // Center X of the paddle
float ballX = 400, ballY = 64;      // Center (X, Y) of the ball
float velX = START_VX, velY = START_VY; // Current ball speed
bool moving = false;                // false = waiting for Space key
bool leftKey = false, rightKey = false; // Arrow keys state

// ---------------------------------------------------------------- 3. Helper Functions
// Draw a filled rectangle from bottom-left corner (x, y)
void rect(float x, float y, float w, float h) {
    glBegin(GL_POLYGON);        // Start drawing a filled shape
    glVertex2f(x, y);           // Bottom-left point
    glVertex2f(x + w, y);       // Bottom-right point
    glVertex2f(x + w, y + h);   // Top-right point
    glVertex2f(x, y + h);       // Top-left point
    glEnd();                    // Finish drawing
}

// Get X position of brick in column c
float brickX(int c) { return BRICK_LEFT + c * (BRICK_W + BRICK_GAP); }

// Get Y position of brick in row r
float brickY(int r) { return BRICK_TOP - r * (BRICK_H + BRICK_GAP) - BRICK_H; }

// ---------------------------------------------------------------- 4. Reset Functions
// Bring all bricks back
void resetBricks() {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            brick[r][c] = true;
}

// Put the ball back on the paddle
void resetBall() {
    moving = false;                         // Stop the ball
    ballX = paddleX;                        // Center on paddle
    ballY = PADDLE_Y + PADDLE_H + BALL_R;   // Sit on top of paddle
    velX = START_VX;                        // Reset X speed
    velY = START_VY;                        // Reset Y speed
}

// ---------------------------------------------------------------- 5. Setup Screen
// Run once at start
void init() {
    glClearColor(0.06, 0.10, 0.18, 1.0);   // Dark blue background color
    glMatrixMode(GL_PROJECTION);           // Camera setup mode
    glLoadIdentity();                      // Reset camera
    gluOrtho2D(0, WIN_W, 0, WIN_H);        // Set 2D screen size (0 to 800, 0 to 600)
    glMatrixMode(GL_MODELVIEW);            // Drawing mode
    glLoadIdentity();                      // Reset drawing matrix
}

// ---------------------------------------------------------------- 6. Draw Everything
void display() {
    glClear(GL_COLOR_BUFFER_BIT);           // Clear old frame

    // Draw outer border lines
    glColor3f(0.70, 0.80, 0.90);            // Light blue-gray color
    glLineWidth(2);                         // Line thickness
    glBegin(GL_LINE_LOOP);                  // Start closed border line
    glVertex2f(WALL, WALL);                 // Bottom-left
    glVertex2f(WIN_W - WALL, WALL);         // Bottom-right
glVertex2f(WIN_W - WALL, WIN_H - WALL); // Top-right
    glVertex2f(WALL, WIN_H - WALL);         // Top-left
    glEnd();                                // End border line

    // Draw all unbroken bricks
    for (int r = 0; r < ROWS; r++) {
        if (r == 0) glColor3f(0.75, 0.50, 1.00); // Row 0 color: Purple
        if (r == 1) glColor3f(0.45, 0.65, 1.00); // Row 1 color: Blue
        if (r == 2) glColor3f(0.40, 0.85, 0.95); // Row 2 color: Cyan
        if (r == 3) glColor3f(0.40, 0.90, 0.75); // Row 3 color: Mint green
        for (int c = 0; c < COLS; c++)
            if (brick[r][c])                // Draw only if brick is not broken
                rect(brickX(c), brickY(r), BRICK_W, BRICK_H);
    }

    // Draw the paddle
    glColor3f(0.65, 0.85, 1.00);
    rect(paddleX - PADDLE_W / 2, PADDLE_Y, PADDLE_W, PADDLE_H);

    // Draw the ball
    glColor3f(0.96, 0.98, 1.00);            // White color
    rect(ballX - BALL_R, ballY - BALL_R, 2 * BALL_R, 2 * BALL_R);

    glutSwapBuffers();                      // Show new frame on screen
}

// ---------------------------------------------------------------- 7. Collision & Counting
// Check if ball touches a rectangle
bool hits(float x, float y, float w, float h) {
    return ballX + BALL_R > x && ballX - BALL_R < x + w &&
        ballY + BALL_R > y && ballY - BALL_R < y + h;
}

// Count how many bricks are left
int bricksLeft() {
    int n = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (brick[r][c]) n++;
    return n;
}

// Break a brick if the ball hits it
void hitBricks() {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (brick[r][c] && hits(brickX(c), brickY(r), BRICK_W, BRICK_H)) {
                brick[r][c] = false;        // Break the brick
                velY = -velY;               // Bounce ball vertically
                return;                     // Stop checking this frame
            }
}

// ---------------------------------------------------------------- 8. Game Loop (60 FPS)
void timer(int value) {
    // Move paddle left or right
    if (leftKey)  paddleX -= PADDLE_SPEED;
    if (rightKey) paddleX += PADDLE_SPEED;

    // Keep paddle inside the walls
    if (paddleX - PADDLE_W / 2 < WALL)            paddleX = WALL + PADDLE_W / 2;
    if (paddleX + PADDLE_W / 2 > WIN_W - WALL)    paddleX = WIN_W - WALL - PADDLE_W / 2;

    if (!moving) {
        // Ball follows paddle before game starts
        ballX = paddleX;
        ballY = PADDLE_Y + PADDLE_H + BALL_R;
    }
    else {
        // Move the ball
        ballX += velX;
        ballY += velY;

        // Bounce off left and right walls
        if (ballX - BALL_R < WALL) { ballX = WALL + BALL_R; velX = -velX; }
        if (ballX + BALL_R > WIN_W - WALL) { ballX = WIN_W - WALL - BALL_R; velX = -velX; }

        // Bounce off top wall
        if (ballY + BALL_R > WIN_H - WALL) { ballY = WIN_H - WALL - BALL_R; velY = -velY; }

        // Bounce off the paddle
        if (velY < 0 && ballY - BALL_R <= PADDLE_Y + PADDLE_H && ballY - BALL_R > PADDLE_Y) {
            if (ballX > paddleX - PADDLE_W / 2 - BALL_R && ballX < paddleX + PADDLE_W / 2 + BALL_R) {
                ballY = PADDLE_Y + PADDLE_H + BALL_R;
                velY = -velY;
                velX = (ballX - paddleX) / 20;   // Change angle based on hit spot
                if (velX == 0) velX = 1;
            }
        }

        // Check brick hits
        hitBricks();

        // Ball fell down: reset ball
        if (ballY - BALL_R < 0) resetBall();

        // All bricks broken: start new round
        if (bricksLeft() == 0) { resetBricks(); resetBall(); }
    }

    glutPostRedisplay();                  // Redraw the screen
    glutTimerFunc(1000 / 60, timer, 0);   // Run timer again in 1/60 sec
}

// ---------------------------------------------------------------- 9. Keyboard Controls
// Normal keys (Spacebar)
void keyDown(unsigned char key, int x, int y) {
    if (key == ' ' && !moving) moving = true;   // Launch ball on Space
}

// Arrow key pressed
void specialDown(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT)  leftKey = true;
    if (key == GLUT_KEY_RIGHT) rightKey = true;
}

// Arrow key released
void specialUp(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT)  leftKey = false;
    if (key == GLUT_KEY_RIGHT) rightKey = false;
}

// ---------------------------------------------------------------- 10. Window Resize
void reshape(int w, int h) {
    glViewport(0, 0, w, h);   // Fit drawing area to window size
}

// ---------------------------------------------------------------- 11. Main Function
int main(int argc, char** argv) {
    glutInit(&argc, argv);                         // Start GLUT
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);   // Smooth double buffer + RGB colors
    glutInitWindowSize(WIN_W, WIN_H);              // Set window size
    glutCreateWindow("Breakout - simple");         // Create window with title

    init();        // Setup screen
    resetBricks(); // Place all bricks
    resetBall();   // Place ball on paddle

    glutDisplayFunc(display);        // Set draw function
    glutKeyboardFunc(keyDown);       // Set Spacebar function
    glutSpecialFunc(specialDown);    // Set arrow press function
    glutSpecialUpFunc(specialUp);    // Set arrow release function
    glutReshapeFunc(reshape);        // Set resize function

    glutTimerFunc(1000 / 60, timer, 0); // Start game loop
    glutMainLoop();                     // Keep window running
    return 0;
}
