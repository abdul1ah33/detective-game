#include<GL/glut.h>
#include<stdio.h>
#include "quests.h"
#include "characters.h"
#include "world.h"
#include "camera.h"

extern void printSome(char *str, int x, int y, float r, float g, float b);
extern void drawSquare(float x, float y, float len, float r, float g, float b);

questObjective quests[] = {{"Talk to the Chief of Police", false, 0, 1}, {"Examine the office", false, 0, 3},
                           {"Question the suspects in the Dining Room", false, 0, 4}};

int activeQuest = 0;
int policeCount = 0;
int butlerCount = 0;
int wifeCount = 0;
int bellCount = 0;
int millerCount = 0;

void printObjective(void)
{
    /*if all quests are done, go to the end screen
    if (activeQuest == totalQuests - 1 && quests[activeQuest].done)
    {

    } */

    //draw a background box for the objective
    drawSquare(10, 630, 200, 0.0f, 0.0f, 0.0f);

    //print the active quest description
    printSome((char*)quests[activeQuest].description, 20, 630, 1.0f, 1.0f, 1.0f);

    //if the quest has multiple steps, print the progress
    if (quests[activeQuest].maxSteps > 1)
    {
        char progressText[50];
        sprintf(progressText, "Progress: %d / %d",
                quests[activeQuest].currentStep,
                quests[activeQuest].maxSteps);
        printSome(progressText, 20, 610, 0.7f, 0.7f, 0.7f);
    }
}

void questLogic(void)
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 700, 0, 700);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);

    if(activeQuest == 0 && !policeDialogue1.heard && status == policeCloseup)
    {
        if(policeCount > 12) policeCount = 12;
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome("Chief Jones:", 15, 70, 1.0f, 1.0f, 1.0f);
                printSome(policeDialogue1.lines[policeCount], 15, 50, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
    }

    glEnable(GL_DEPTH_TEST);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}
