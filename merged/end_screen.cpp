#include <GL/glut.h>
#include <math.h>
#include<stdio.h>
#include "end_screen.h"


// a filled rectangle from (x1, y1) to (x2, y2)
static void rect(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
        glVertex2f(x1, y1); glVertex2f(x2, y1);
        glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

// only the border of a rectangle
static void frame(float x1, float y1, float x2, float y2)
{
    glBegin(GL_LINE_LOOP);
        glVertex2f(x1, y1); glVertex2f(x2, y1);
        glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

// a filled circle
static void circle(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < 40; i++) {
        float a = i * 2 * 3.14159265f / 40;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

// text centred on x = 350 (the middle of the screen)
static void centerText(float y, const char *s, void *font)
{
    int w = glutBitmapLength(font, (const unsigned char *)s);   // width in pixels
    float units = w * 700.0f / glutGet(GLUT_WINDOW_WIDTH);      // pixels -> our 700 units
    glRasterPos2f(350 - units / 2, y);
    for (; *s; s++)
        glutBitmapCharacter(font, *s);
}

// text starting at x
static void text(float x, float y, const char *s, void *font)
{
    glRasterPos2f(x, y);
    for (; *s; s++)
        glutBitmapCharacter(font, *s);
}

void drawEndScreen()
{
    // switch to 2D: (0, 0) = bottom-left, (700, 700) = top-right
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 700, 0, 700);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);   // 2D on top of everything
    glLineWidth(2.0f);

    // the dark room + lamp light: circles from dark (big) to warm (small), like the menu
    glColor3f(0.0f, 0.0f, 0.0f);         rect(0, 0, 700, 700);
    glColor3f(0.18f, 0.13f, 0.05f);      circle(350, 330, 600);
    glColor3f(0.30f, 0.23f, 0.10f);      circle(350, 330, 480);
    glColor3f(0.53f, 0.41f, 0.20f);      circle(350, 330, 380);
    glColor3f(0.72f, 0.56f, 0.28f);      circle(350, 330, 280);

    // the folder: brown
    glColor3f(0.53f, 0.41f, 0.20f);
    rect(140, 130, 560, 592);
    glColor3f(0.0f, 0.0f, 0.0f);
    frame(140, 130, 560, 592);

    // the paper on it: beige like the menu's labels
    glColor3f(0.98f, 0.86f, 0.65f);
    rect(160, 150, 540, 575);
    glColor3f(0.0f, 0.0f, 0.0f);
    frame(160, 150, 540, 575);

    // title + a line under it
    centerText(520, "CASE CLOSED", GLUT_BITMAP_TIMES_ROMAN_24);
    rect(200, 500, 500, 503);

    // the closing lines
    centerText(455, "Justice has been served.", GLUT_BITMAP_HELVETICA_18);
    centerText(415, "No matter how well it is hidden,", GLUT_BITMAP_HELVETICA_12);
    centerText(397, "the truth always comes to light.", GLUT_BITMAP_HELVETICA_12);
    centerText(345, "Thank you for playing, Detective.", GLUT_BITMAP_HELVETICA_18);

    // the stamp: dark red like the menu's strings, thick border with SOLVED inside
    glColor3f(0.5f, 0.0f, 0.0f);
    glLineWidth(4.0f);
    frame(260, 220, 440, 290);
    glLineWidth(2.0f);
    centerText(247, "SOLVED", GLUT_BITMAP_TIMES_ROMAN_24);

    // a yellow sticky note on the top-right corner, with a grey pin
    glColor3f(0.97f, 0.90f, 0.22f);
    rect(470, 540, 570, 600);
    glColor3f(0.0f, 0.0f, 0.0f);
    frame(470, 540, 570, 600);
    text(488, 562, "Case #26", GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.7f, 0.7f, 0.7f);

    // under the folder: a beige label like the menu's
    glColor3f(0.98f, 0.86f, 0.65f);
    rect(270, 80, 430, 108);
    glColor3f(0.0f, 0.0f, 0.0f);
    frame(270, 80, 430, 108);
    centerText(89, "Press Esc to quit", GLUT_BITMAP_HELVETICA_12);

    // back to 3D
    glLineWidth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}
