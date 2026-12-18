#include<GL/glut.h>
#include<stdlib.h>
#include<math.h>
#include<stdio.h>
#include<string.h>
#include "hack_game.h"
#include "quests.h"

// level 2 of Nour's game, everything static so it doesn't clash with the detective game

bool laptopHacked = false;
bool hackActive = false;

static int logWidth = 100;             //the logical width and
static int logHeight = 100;            //height for coordinates
static int centerX = logWidth/2;
static int centerY = logHeight/2;
static int sqWid = 10;   //width of the square we control
static int AlphaX = 0;   //values of x and
static int AlphaY = 0;   //y to move it
static bool isAliveS[5] = {true, true, true, true, true};   //to check on the edible squares
static int valuesXS[5] = {10, 70, 40, 50, 60};    //coordinates for the
static int valuesYS[5] = {30, 20, 80, 10, 70};    //edible squares
static int miniWid = 5;                         //and their width
static int valuesXT[5] = {20, 30, 80, 50, 60};
static int valuesYT[5] = {50, 20, 90, 60, 10};
static int miniSide = 5;
static int totalScore = 0;
static int status = -2; //-2 for the intro screen, 2 for the level, -1 win, -50 game over
static int currentLevel = 2;
static int inBetween = -1;  //for the start and end screens
static int levelOver = 5;

// collisions used to be checked in display, but the detective game redraws every 10ms
// so the triangles would drain the score instantly. now they're checked once per move
static void checkCollisions()
{
    for(int i = 0; i < 5; i++)
    {
        int playerLeft   = centerX - sqWid/2 + AlphaX;  //for easier access, put the values
        int playerRight  = centerX + sqWid/2 + AlphaX;  //of the big square in variables
        int playerBottom = centerY - sqWid/2 + AlphaY;
        int playerTop    = centerY + sqWid/2 + AlphaY;

        int targetLeft   = valuesXS[i];             //same thing with the mini squares
        int targetRight  = valuesXS[i] + miniWid;
        int targetBottom = valuesYS[i];
        int targetTop    = valuesYS[i] + miniWid;

        if(isAliveS[i] &&
           playerLeft < targetRight  &&
           playerRight > targetLeft  &&
           playerBottom < targetTop  &&
           playerTop > targetBottom)     //if mini square is alive and has overlapped with the big square
        {
            isAliveS[i] = false;          //kill it and add to the score
            totalScore += 20;
            levelOver -= 1;
        }
    }

    for(int i = 0; i < 5; i++)
    {
        int playerLeft   = centerX - sqWid/2 + AlphaX;  //for easier access, put the values
        int playerRight  = centerX + sqWid/2 + AlphaX;  //of the big square in variables
        int playerBottom = centerY - sqWid/2 + AlphaY;
        int playerTop    = centerY + sqWid/2 + AlphaY;

        int targetLeft   = valuesXT[i];             //same thing with the mini triangles
        int targetRight  = valuesXT[i] + miniSide;
        int targetBottom = valuesYT[i];
        int targetTop    = valuesYT[i] + miniSide;

        if(playerLeft < targetRight  &&
           playerRight > targetLeft  &&
           playerBottom < targetTop  &&
           playerTop > targetBottom)
        {
            totalScore -= 5;
        }
    }
}

static void keyboard(unsigned char key, int x, int y)
{
    if(status == -1)  //hacked, any key goes back to the house
    {
        hackActive = false;
        laptopHacked = true;
        glutPostRedisplay();
        return;
    }

    if(key == 'q') hackActive = false;    //the quit button (back to the house, not exit)
    if((key == 10 || key == 13) && status == -2) status = currentLevel;   //apparently enter returns 2 values??, changes status from start window to level

    bool moved = true;
    if(key == 'w' && centerY+sqWid+AlphaY <= 100 && status > 0)
        AlphaY += 5;
    else if(key == 'd' && centerX+sqWid+AlphaX <= 100 && status > 0)
        AlphaX += 5;
    else if(key == 's' && centerY-sqWid+AlphaY >= 0 && status > 0)
        AlphaY -= 5;
    else if(key == 'a'&& centerX-sqWid+AlphaX >= 0 && status > 0)
        AlphaX -= 5;
    else moved = false;

    if(moved) checkCollisions();
    glutPostRedisplay();
}

static void specialKeyboard(int key, int x, int y) //I kept both functions so the square can move however the player wants!
{
    bool moved = true;
    if(key == GLUT_KEY_UP && centerY+sqWid+AlphaY <= 100 && status > 0)
        AlphaY += 5;
    else if(key == GLUT_KEY_DOWN && centerY-sqWid+AlphaY >= 0 && status > 0)
        AlphaY -= 5;
    else if(key == GLUT_KEY_RIGHT && centerX+sqWid+AlphaX <= 100 && status > 0)
        AlphaX += 5;
    else if(key == GLUT_KEY_LEFT && centerX-sqWid+AlphaX >= 0 && status > 0)
        AlphaX -= 5;
    else moved = false;

    if(moved) checkCollisions();
    glutPostRedisplay();
}

static void drawSquares(int x, int y, int wid, bool alive)
{
    if(alive) //if the mini square has not yet been eaten, draw it
    {
        glBegin(GL_POLYGON);
            glVertex2d(x, y);
            glVertex2d(x+wid, y);
            glVertex2d(x+wid, y+wid);
            glVertex2d(x, y+wid);
        glEnd();
    }
}

static void drawTriangles(int x, int y, int side)
{
    glBegin(GL_TRIANGLES);
        glVertex2d(x, y);
        glVertex2d(x+side, y);
        glVertex2d(x+(side/2), y+side);
    glEnd();
}

static void PrintSome(char *str, int x, int y)
{
    int len = strlen(str);
    glColor3f(1.0, 1.0, 1.0);
    glRasterPos2d(x, y);

    for(int i = 0; i < len; i++)
    {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, str[i]);
    }

    glFlush();
}

static void display(void)
{
    // the detective game is 3D, so switch to Nour's flat 0-100 view first
    glPushAttrib(GL_COLOR_BUFFER_BIT | GL_ENABLE_BIT | GL_LINE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glClearColor(0.0, 0.0, 0.0, 0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, logWidth, 0.0, logHeight);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glClear(GL_COLOR_BUFFER_BIT);
    glLineWidth(7.0f);

    glColor3f(0.5, 0.5, 1.0);

    if(status == -1)
    {
        PrintSome("laptop has been hacked !!!", 38, 50);
    }

    if(status == -2)
    {
        PrintSome("Start Computer Hacking ...", centerX-11, centerY+2);
        PrintSome("Press [Enter] to continue", centerX-11, centerY-3);
        inBetween = status;
    }

    if(status == 2)
    {
        glColor3f(0.5, 0.5, 1.0);
        for(int i = 0; i < 5; i++)
        {
            drawSquares(valuesXS[i], valuesYS[i], miniWid, isAliveS[i]);
        }

        glColor3f(0.0, 1.0, 1.0);
        for(int i = 0; i < 5; i++)
        {
            drawTriangles(valuesXT[i], valuesYT[i], miniSide);
        }

        glColor3f(1.0, 0.0, 0.0);

        glBegin(GL_POLYGON);   //had to draw the big square after the small ones so when overlapping, it would be on top
            glVertex2d(centerX-sqWid/2+AlphaX, centerY-sqWid/2+AlphaY);
            glVertex2d(centerX-sqWid/2+AlphaX, centerY+sqWid/2+AlphaY);
            glVertex2d(centerX+sqWid/2+AlphaX, centerY+sqWid/2+AlphaY);
            glVertex2d(centerX+sqWid/2+AlphaX, centerY-sqWid/2+AlphaY);
        glEnd();

        char scoreBuffer[50];
        sprintf(scoreBuffer, "Score: %d", totalScore); //concat the score int value onto char *
        PrintSome(scoreBuffer, 2, 95);

        char timerBuffer[50];
        sprintf(timerBuffer, "Timer: %d", gameTimer); //concat the timer int value onto char *
        PrintSome(timerBuffer, 90, 95);

        PrintSome("Quit: Q", 85, 5);

        if(totalScore == 100 || levelOver <= 0)  //when reaching max score, enter the end screen
        {
            status = -1;
            laptopHacked = true;
        }
        if(totalScore < 0) status = -50;
    }

    if(status == -50)
    {
        PrintSome("Game Over :(", 40, 70);
        PrintSome("Q - Quit", 40, 35);
    }

    glPopAttrib();   // give the 3D game its colors/lighting back
    glutSwapBuffers();
    glFlush();
}

// to check whether the player is still in the "press enter screen", so later, we don't start time until the player press enter
bool hackOnIntro() { return status == -2; }

void hackTimeUp() { status = -50; }   //show the game over screen

/* ---------- what the detective game calls ---------- */

void startHackGame()
{
    status = -2;
    totalScore = 0;
    AlphaX = 0;
    AlphaY = 0;
    levelOver = 5;
    gameTimer = 30;
    for(int i = 0; i < 5; i++) isAliveS[i] = true;
    hackActive = true;
    glutPostRedisplay();
}

void hackDisplay()                                  { display(); }
void hackKeyboard(unsigned char key, int x, int y)  { keyboard(key, x, y); }
void hackSpecial(int key, int x, int y)             { specialKeyboard(key, x, y); }
