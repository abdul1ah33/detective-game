#include <GL/glut.h>
#include <stdio.h>
#include<string.h>
#include "office.h"
#include "safe.h"
#include "quests.h"

char password[21] = "";
const char* labels[12] = { "1","2","3","4","5","6","7","8","9","C","0","E" };
bool wrong = false;

void printKeypad(char *str, int x, int y, float r, float g, float b)
{
    glColor3f(r, g, b);
    glRasterPos2d(x, y);
    for(int i=0; i<strlen(str); i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, str[i]);
}

void mouseKeypad(int btn, int mouseState, int x, int y)
{
    if (btn == GLUT_LEFT_BUTTON && mouseState == GLUT_DOWN)
    {
        float logX = 1.0 * x * 100 / 1000;
        float logY = 1.0 * (650 - y) * 100 / 650;

        for (int row = 0; row < 4; row++)
            for (int col = 0; col < 3; col++) {
                float bx = 39.3f + col * 8.0f;
                float by = 31.5f + (3-row) * 8.0f;
                int idx = row * 3 + col;

                if(logX >= bx && logX <= bx+5.6f && logY >= by && logY <= by+5.6f)
                {
                    if(strcmp(labels[idx], "C") == 0) {
                    password[0] = '\0';
                    }
                    else if(strcmp(labels[idx], "E") == 0) {
                        if(strcmp(password, "  4    4    8    7  ") == 0)
                        {
                            safeOpen = true;
                            keypadOpen = false;
                        }
                        else
                        {
                            wrong = true;
                            password[0] = '\0';
                            glutPostRedisplay();
                            return;
                        }
                    }
                    else {
                            wrong = false;
                            if(strlen(password) < 20) {
                                sprintf(password + strlen(password), "  %s  ", labels[idx]);
                        }
                    }
                    glutPostRedisplay();
                    return;
                }
        }
    }
}

void drawKeypad(void)
{
    glDisable(GL_DEPTH_TEST);   /* keypad is 2D overlay so we need to disable depth */

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 100, 0, 100);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glLineWidth(2.0f);

    //following the safe design in office.cpp: 13x21 keypad, and colors copy-pasted from it
    glColor3f(0.12f, 0.12f, 0.13f);
    glBegin(GL_QUADS);
        glVertex2d(37, 29);
        glVertex2d(63, 29);
        glVertex2d(63, 71);
        glVertex2d(37, 71);
    glEnd();

    glLineWidth(4.0);
    glColor3f(0.32f, 0.32f, 0.33f);
    glBegin(GL_LINE_STRIP);
        glVertex2d(37, 29); glVertex2d(37, 71); glVertex2d(63, 71);
    glEnd();

    glColor3f(0.70f, 0.70f, 0.72f);
    for (int row = 0; row < 4; row++)
        for (int col = 0; col < 3; col++) {
            float bx = 39.3f + col * 8.0f;
            float by = 31.5f + (3-row) * 8.0f;
            glBegin(GL_QUADS);
                glVertex2d(bx, by);
                glVertex2d(bx+5.6f, by);
                glVertex2d(bx+5.6f, by+5.6f);
                glVertex2d(bx, by+5.6f);
            glEnd();
        }

    glColor3f(0.9f, 0.9f, 0.9f);
    for (int row = 0; row < 4; row++)
        for (int col = 0; col < 3; col++) {
            float bx = 39.3f + col * 8.0f;
            float by = 31.5f + (3-row) * 8.0f;
            glBegin(GL_LINE_STRIP);
                glVertex2d(bx, by); glVertex2d(bx, by+5.6f); glVertex2d(bx+5.6f, by+5.6f);
            glEnd();
        }

    for (int row = 0; row < 4; row++)
        for (int col = 0; col < 3; col++) {
            float bx = 39.3f + col * 8.0f;
            float by = 31.5f + (3-row) * 8.0f;

            int idx = row * 3 + col;
            printKeypad((char*)labels[idx], bx+2.6f, by+2.4f, 0.0f, 0.0f, 0.0f);
        }

    glColor3f(0.0f, 0.067f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2d(39, 63);
        glVertex2d(61, 63);
        glVertex2d(61, 69);
        glVertex2d(39, 69);
    glEnd();

    glColor3f(0.000f, 0.031f, 0.000f);
    glBegin(GL_QUADS);
        glVertex2d(40, 64);
        glVertex2d(60, 64);
        glVertex2d(60, 68);
        glVertex2d(40, 68);
    glEnd();

    printKeypad(password, 41, 65, 0.0f, 1.0f, 0.0f);
    if(wrong) printKeypad("X", 58, 65, 1.0f, 0.0f, 0.0f);
}
