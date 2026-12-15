#include<GL/glut.h>
#include<stdio.h>
#include<string.h>
#include "quests.h"
#include "characters.h"
#include "world.h"
#include "camera.h"
#include "office.h"
#include "safe.h"
#include "hack_game.h" //you call startHackGame(); to start the game
extern bool laptopHacked;   // turns true only when the player wins (global variable)
// after the hack is complete, the user returns directly to the main game


extern void printSome(char *str, int x, int y, float r, float g, float b);
extern void drawSquare(float x, float y, float len, float r, float g, float b);

questObjective quests[] = {{"Talk to the Chief of Police", false, 0, 1}, {"Examine the office", false, 0, 5},
                           {"Question the suspects in the Dining Room", false, 0, 4}, {"Find the PIN to unlock the safe", false, 2, 4},
                           {"Hack the computer to find more information", false, 0, 1},
                           {"Tell the Chief of Police who the real murderer is", false, 0, 1}};

int activeQuest = 0;
const char** activeObjectText = NULL;
int objectLineCount = 0;
float textTimer = 0.0f;
bool keypadOpen = false;
int gameTimer = 30;

int policeCount = 0;
int butlerCount = 0;
int wifeCount = 0;
int bellCount = 0;
int millerCount = 0;

const char* computerTextLocked[] = {
    "Mr Smith's personal computer. It remains locked after his demise",
    "and would need to get hacked into for a more thorough investigation."
};

const char* computerTextHacked[] = {
    "This is temporary text until I actually think of a clue"
};

const char* bookshelfText[] = {
    "A bookshelf carrying an assortment of books.",
    "Topics vary from classical novels to financial research."
};

const char* safeTextLocked[] = {
    "Mr Smith's locked safe, requiring a four-digit number to unlock.",
    "Perhaps the passkey is made up of numbers that were very important to him?"
};

const char* safeTextOpen[] = {
    "Mr Smith's safe has been opened. It carries documents proving embezzlement and fraud in his company.",
    "Another paper shows a list of names, with two of them being circled: Miller, and Bell."
};

const char* chalkText[] = {
    "The place where the body was found. The victim was found to have died from asphyxiation,",
    "with clear markings of a grip around his throat. Next to the body lay a ripped pearl bracelet,",
    "Who could have dropped it here?"
};

const char* windowText[] = {
    "A broken window. The lack of glass shards on the floor shows that it has been broken",
    "from the inside of the office. Policemen found a kettle throw in the front lawn amongst the shards,",
    "showing that that was the item used to break through."
};

const char* fridgeText[] = {
    "Just your average fridge, nothing strange here."
};

const char* ovenText[] = {
    "An oven. It still carries some remnant of heat from the dinner that turned into a crime scene."
};

const char* boxText[] = {
    "An open box. The only item in it is this perfectly-sized and very detailed screwdriver."
};

const char* breakerText[] = {
    "According to Chief Jones, this is where they found a young servant after she was bribed",
    "to cut the power. Unfortunately, she never got to spent that money, as whoever paid her off",
    "wasn't planning on letting her walk out of this place tonight."
};

const char* plantText[] = {
    "The second thing the detective notices when entering through the front door is the pots of indoor plants.",
    "He finds himself wondering how many of them there are around this house."
};

objectInteract interactions[] = {
    { "Computer",      false, computerTextLocked,   2 },
    { "Bookshelf",     false, bookshelfText,        2 },
    { "Safe",          false, safeTextLocked,       2 },   //safe starts locked
    { "Chalk outline", false, chalkText,            3 },
    { "Broken window", false, windowText,           3 },
    { "Fridge",        true , fridgeText,           1 },
    { "Oven",          true , ovenText,             1 },
    { "Open box",      true , boxText,              1 },
    { "Breaker box",   true , breakerText,          3 },
    { "plant1",        false, plantText,            2 },
    { "plant2",        false, plantText,            2 },
    { "plant3",        false, plantText,            2 },
    { "plant4",        false, plantText,            2 }
};

void Timer(int value) {
    if(value == 0) //timer for object interactions
    {
        if (activeObjectText != NULL) {
        textTimer += 0.01f;

        float duration = 1.0f * objectLineCount + 2.0f;

        if (textTimer >= duration) {
            activeObjectText = NULL;
            objectLineCount = 0;
            textTimer = 0.0f;
            }
        }
        glutTimerFunc(10, Timer, 0);
        glutPostRedisplay();
    }

    if(value == 1)
    {
        if(laptopHacked) glutTimerFunc(10, Timer, 0);
        else
        {
            gameTimer--;
            glutTimerFunc(1000, Timer, 1);
            glutPostRedisplay();
        }
    }
}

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
        drawSquare(10, 610, 200, 0.0f, 0.0f, 0.0f);
        char progressText[50];

        if(activeQuest == 3)
        {
            sprintf(progressText, "Hints: %d / %d",
            quests[activeQuest].currentStep,
            quests[activeQuest].maxSteps);
        }
        else
        {
            sprintf(progressText, "Progress: %d / %d",
            quests[activeQuest].currentStep,
            quests[activeQuest].maxSteps);
        }
        printSome(progressText, 20, 610, 0.7f, 0.7f, 0.7f);
    }
}

void printObject(void)
{
    if (activeObjectText == NULL || objectLineCount == 0) return;

    // find the widest line using actual glyph widths
    int maxW = 0;
    for (int i = 0; i < objectLineCount; i++) {
        int w = glutBitmapLength(GLUT_BITMAP_HELVETICA_12,
                                 (const unsigned char*)activeObjectText[i]);
        if (w > maxW) maxW = w;
    }

    int boxW = maxW + 20;
    int boxH = objectLineCount * 20 + 10;
    int boxX = 350 - boxW / 2;
    int boxY = 20;

    // box
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2d(boxX,        boxY);
        glVertex2d(boxX + boxW, boxY);
        glVertex2d(boxX + boxW, boxY + boxH);
        glVertex2d(boxX,        boxY + boxH);
    glEnd();

    // each line, centered using its ACTUAL pixel width
    for (int i = 0; i < objectLineCount; i++) {
        int w = glutBitmapLength(GLUT_BITMAP_HELVETICA_12,
                                 (const unsigned char*)activeObjectText[i]);
        int textX = 350 - w / 2 + 60;
        int textY = boxY + boxH - 18 - (i * 20);
        printSome((char*)activeObjectText[i], textX, textY, 1.0f, 1.0f, 1.0f);
    }
}

void objectInteraction(const char* objectName)
{
    if(activeQuest >= 1)
    {
        if(safeOpen == true) interactions[2].text = safeTextOpen;

        textTimer = 0.0f;

        for(int i = 0; i < 13; i++)
        {
            if(strcmp(objectName, interactions[i].objectName) == 0)
            {
                activeObjectText = interactions[i].text;
                objectLineCount = interactions[i].lineCount;

                if(!interactions[i].interacted)
                {
                    if(activeQuest == 1)quests[1].currentStep++;
                    interactions[i].interacted = true;
                }
                break;
            }
        }
    }

    if((strcmp(objectName, "plant1") == 0 || strcmp(objectName, "plant2") == 0 || strcmp(objectName, "plant3") == 0
           || strcmp(objectName, "plant4") == 0) && !interactions[9].interacted && activeQuest != 0)
        {
            quests[3].currentStep++;
            interactions[9].interacted = true;
            interactions[10].interacted = true;
            interactions[11].interacted = true;
            interactions[12].interacted = true;
        }

    if(activeQuest == 3)
    {
        if(strcmp(objectName, "Safe") == 0)
        {
            keypadOpen = true;
        }
    }

    if(activeQuest == 4)
    {
        if(strcmp(objectName, "Computer") == 0)
        {
            startHackGame();
            glutTimerFunc(1000, Timer, 1);
        }
    }

    if(laptopHacked && interactions[0].text != computerTextHacked)
    {
        interactions[0].text = computerTextHacked;
        interactions[0].lineCount = 1;
    }
}

void questLogic(void)
{
    if (quests[activeQuest].currentStep >= quests[activeQuest].maxSteps && activeQuest != 3)
    {
        quests[activeQuest].done = true;

        /*if(activeQuest == 0)
        {
            activeQuest = 4; //temporarily skipping the object interaction
        }
        else*/
            activeQuest++;
    }

    if(activeQuest == 0 && !policeDialogue1.heard && status == policeCloseup)
    {
            glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome("Chief Jones:", 25, 70, 1.0f, 1.0f, 1.0f);
                printSome(policeDialogue1.lines[policeCount], 25, 50, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
    }

    if(activeQuest >= 2)
    {
        switch(status)
        {
            case 2:
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(butlerDialogue.lines[butlerCount], 25, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;

            case 3:
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(wifeDialogue.lines[wifeCount], 25, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;

            case 4:
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(millerDialogue.lines[millerCount], 25, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;

            case 5:
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(bellDialogue.lines[bellCount], 25, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;
        }
    }

    if(activeQuest == 3)
    {
        if(keypadOpen) drawKeypad();
        if(safeOpen == true)
        {
            quests[3].done = true;
            activeQuest++;
        }
    }

    if (activeQuest == 4 && laptopHacked)
    {
        quests[4].currentStep++;
    }
}
