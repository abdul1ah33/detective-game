#include<GL/glut.h>
#include "quests.h"
#include "characters.h"
#include "world.h"

extern void printSome(char *str, int x, int y, float r, float g, float b);
extern void drawSquare(float x, float y, float len, float r, float g, float b);

questObjective quests[] = {{"Talk to the Chief of Police", false, 0, 1}, {"Examine the office", false, 0, 3},
                           {"Question the suspects in the Dining Room", false, 0, 4}};

int activeQuest = 0;

void printObjective(void)
{
    void printObjective(void)
{
    /*if all quests are done, go to the end screen
    if (activeQuest == totalQuests - 1 && quests[activeQuest].done)
    {

    } */

    //draw a background box for the objective
    drawSquare(10, 630, 350, 0.0f, 0.0f, 0.0f); // Black box

    //print the active quest description
    printSome((char*)quests[activeQuest].description, 20, 630, 1.0f, 1.0f, 1.0f);

    //if the quest has multiple steps, print the progress
    if (quests[activeQuest].maxSteps > 1)
    {
        char progressText[50];
        sprintf(progressText, "Progress: %d / %d",
                quests[activeQuest].currentSteps,
                quests[activeQuest].maxSteps);
        printSome(progressText, 20, 610, 0.7f, 0.7f, 0.7f);
    }
}

void questLogic(void)
{

}
