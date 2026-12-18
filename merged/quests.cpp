#include<GL/glut.h>
#include<stdio.h>
#include<string.h>
#include "quests.h"
#include "characters.h"
#include "world.h"
#include "camera.h"
#include "office.h"
#include "safe.h"
#include "main_menu.h"
#include "end_screen.h"
#include "hack_game.h" //you call startHackGame(); to start the game
extern bool laptopHacked;   // turns true only when the player wins (global variable)
// after the hack is complete, the user returns directly to the main game


/* functions I'm calling from main.cpp */
extern void printSome(char *str, int x, int y, float r, float g, float b);
extern void drawSquare(float x, float y, float len, float r, float g, float b);

/* quests[n] = {quest objective text, completed or not, current step, maximum steps}
    (this last part is for quests that have multiple parts, like investigating the office or collecting clues for the safe)*/
questObjective quests[] = {{"Talk to the Chief of Police", false, 0, 1}, {"Examine the office", false, 0, 5},
                           {"Question the suspects in the Dining Room", false, 0, 4}, {"Find the PIN to unlock the safe", false, 2, 4},
                           {"Hack the computer to find more information", false, 0, 1},
                           {"Tell the Chief of Police who the real murderer is", false, 0, 1}};

int activeQuest = 0;    //the i for looping over quests[]
const char** activeObjectText = NULL;   //to temporarily house the text to be printed onto the screen when interacting with an object
int objectLineCount = 0;    //same thing but for how many line of text there are
float textTimer = 0.0f;     //for the text timer, as the vallue will be set according to how many lines there are
bool keypadOpen = false;
int gameTimer = 30;     //maximum timer for the mini game
bool timerRunning = false;   //so only one countdown runs at a time
bool culpritChosen = false;     //this and the following ones are to help me track the last objective
bool rightAnswer;

/* counters for each character's dialogue */
int policeCount = 0;
int policeCountRight = 0;
int policeCountWrong = 0;
int butlerCount = 0;
int wifeCount = 0;
int bellCount = 0;
int millerCount = 0;

/* the text that shows up on screen when interacting with an object */
const char* computerTextLocked[] = {
    "Mr Smith's personal computer. It remains locked after his demise",
    "and would need to get hacked into for a more thorough investigation."
};

const char* computerTextHacked[] = {
    "The Detective briefly browses through any recently opened files and applications before finding something useful:",
    "Mr Smith has a security camera installed in his office.",
    "The feed barely shows the victim enter his office before it dies with the lack of electricity.",
    "And it seems like it took time for the camera to start up even after the backup generators started.",
    "As, by the time the feed restarts, the crime scene looks exactly as the police had found it.",
    "The detective replays the footage a few times before noticing something right as the camera turns on:",
    "A very brief flash of gray at the door leading between the office and the entrance."
};

const char* bookshelfText[] = {
    "A bookshelf carrying an assortment of books.",
    "Topics vary from classical novels to financial research."
};

const char* safeTextLocked[] = {
    "Mr Smith's locked safe, requiring a four-digit number to unlock.",
    "Perhaps the passkey is made up of numbers that were very important to him?",
    "The detective should pay attention to any numbers found around the house."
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

const char* lampText[] = {
    ""
};

const char* knifeText[] = {
    "A very suspicious-looking, blood-covered knife. But let's not forget that the servant had died of poisoning",
    "and the businessman of a lack of oxygen. Neither of them had any stab wounds. Then why is this knife here, you might be asking?",
    "Well, it seems the kitchen staff weren't very thorough when cleaning up after the dinner, ",
    "as police reports show this is animal blood. Whoever checked the kitchen must have done so in the dark.",
    "Otherwise, how else would they have not noticed this very obvious hygiene hazard?"
};

const char* cabinetText[] = {
    "A regular filing cabinet. Flipping through the things inside show long and boring work reports."
};

const char* bagText[] = {
    "Just a leather bag that Mr Smith had left here before entering his office. Nothing remarkable in it, just some pens and paper."
};

objectInteract interactions[] = {
    { "Computer",       false, computerTextLocked,   2 },
    { "Bookshelf",      false, bookshelfText,        2 },
    { "Safe",           false, safeTextLocked,       3 },   //safe starts locked
    { "Chalk outline",  false, chalkText,            3 },
    { "Broken window",  false, windowText,           3 },
    { "Fridge",         true,  fridgeText,           1 },
    { "Oven",           true,  ovenText,             1 },
    { "Open box",       true,  boxText,              1 },
    { "Breaker box",    true,  breakerText,          3 },
    { "plant1",         false, plantText,            2 },
    { "plant2",         false, plantText,            2 },
    { "plant3",         false, plantText,            2 },
    { "plant4",         false, plantText,            2 },
    { "Desk lamp",      false, lampText,             1 },
    { "Knife",          true,  knifeText,            5 },
    { "Filing cabinet", true,  cabinetText,          1 },
    { "Bag",            true,  bagText,              1 }
};

void Timer(int value) {
    if(value == 0) //timer for object interactions
    {
        if (activeObjectText != NULL) {
        textTimer += 0.01f;

        float duration = 1.5f * objectLineCount + 2.0f;

        if (textTimer >= duration) {
            activeObjectText = NULL;
            objectLineCount = 0;
            textTimer = 0.0f;
            }
        }
        glutTimerFunc(10, Timer, 0);
        glutPostRedisplay();
    }

    if(value == 1) //timer for mini game
    {
        if(!hackActive || laptopHacked)   //quit or won, stop counting
        {
            timerRunning = false;
            return;
        }

        if(!hackOnIntro()) gameTimer--;   //don't count until Enter is pressed

        if(gameTimer <= 0)                //time is up, close the mini game
        {
            hackTimeUp();
            timerRunning = false;
        }
        else glutTimerFunc(1000, Timer, 1);

        glutPostRedisplay();
    }
}

void printNames(char *str, int x, int y, float r, float g, float b)
{
    glColor3f(r, g, b);
    glRasterPos2d(x, y);
    for(int i=0; i<strlen(str); i++)
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, str[i]);
}

void printObjective(void)
{
    /*if all quests are done, go to the end screen
    if (activeQuest == totalQuests - 1 && quests[activeQuest].done)
    {

    } */

    drawSquare(10, 685, 200, 0.0f, 0.0f, 0.0f);
    printSome("CURRENT OBJECTIVE:", 20, 685, 1.0f, 0.9f, 0.2f);

    //draw a background box for the objective
    drawSquare(10, 665, 200, 0.0f, 0.0f, 0.0f);

    //print the active quest description
    printSome((char*)quests[activeQuest].description, 20, 665, 1.0f, 1.0f, 1.0f);

    //if the quest has multiple steps, print the progress
    if (quests[activeQuest].maxSteps > 1)
    {
        drawSquare(10, 645, 200, 0.0f, 0.0f, 0.0f);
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
        printSome(progressText, 20, 645, 0.7f, 0.7f, 0.7f);
    }
}

void printObject(void)
{
    if(status == defaultCam)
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
}

void objectInteraction(const char* objectName)
{
    if(activeQuest >= 1)
    {
        if(safeOpen == true)
        {
            interactions[2].text = safeTextOpen;
            interactions[2].lineCount = 2;
        }

        if(laptopHacked && interactions[0].text != computerTextHacked)
        {
            interactions[0].text = computerTextHacked;
            interactions[0].lineCount = 7;
        }

        textTimer = 0.0f;

        int numInteractions = sizeof(interactions) / sizeof(interactions[0]);
        for(int i = 0; i < numInteractions; i++)
        {
            if(strcmp(objectName, interactions[i].objectName) == 0)
            {
                activeObjectText = interactions[i].text;
                objectLineCount = interactions[i].lineCount;

                if(!interactions[i].interacted)
                {
                    if(activeQuest == 1 && i < 9)quests[1].currentStep++;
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

    if(strcmp(objectName, "Desk lamp") == 0 && !interactions[13].interacted && activeQuest != 0)
       {
           quests[3].currentStep++;
           interactions[13].interacted = true;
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
            if(!timerRunning)
            {
                timerRunning = true;
                glutTimerFunc(1000, Timer, 1);
            }
        }
    }
}

void selectCulprit(int btn, int mouseState, int x, int y)
{
    if (btn == GLUT_LEFT_BUTTON && mouseState == GLUT_DOWN)
    {
        float logX = 1.0 * x * 700 / 1000;
        float logY = 1.0 * (650 - y) * 700 / 650;

        if (activeQuest == 5 && status == policeCloseup)
        {
            if (logX > 450 && logX < 650 && logY > 150 && logY < 250) {
                rightAnswer = true;
                culpritChosen = true;
            }
            else if (logX > 50 && logX < 250 && logY > 350 && logY < 450
                     || logX > 50 && logX < 250 && logY > 150 && logY < 250
                     || logX > 450 && logX < 650 && logY > 350 && logY < 450) {
                rightAnswer = false;
                culpritChosen = true;
                policeCountWrong = 0;
            }
        }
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

    if(activeQuest == 5 && status == policeCloseup)
    {
        if(!culpritChosen)
        {
            glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_QUADS);
            glVertex2d(10, 38); glVertex2d(680, 38);
            glVertex2d(680, 82); glVertex2d(10, 82);
        glEnd();
        printSome(policeDialogue2.lines[0], 25, 60, 1.0f, 1.0f, 1.0f);
        drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);

        glColor3f(0.59f, 0.45f, 0.22f);
        glBegin(GL_QUADS);
            glVertex2d(50, 350);
            glVertex2d(250, 350);
            glVertex2d(250, 450);
            glVertex2d(50, 450);
        glEnd();

        glBegin(GL_QUADS);
            glVertex2d(50, 150);
            glVertex2d(250, 150);
            glVertex2d(250, 250);
            glVertex2d(50, 250);
        glEnd();

        glBegin(GL_QUADS);
            glVertex2d(450, 150);
            glVertex2d(650, 150);
            glVertex2d(650, 250);
            glVertex2d(450, 250);
        glEnd();

        glBegin(GL_QUADS);
            glVertex2d(450, 350);
            glVertex2d(650, 350);
            glVertex2d(650, 450);
            glVertex2d(450, 450);
        glEnd();

        glLineWidth(7.0f);
        glColor3f(0.79f, 0.65f, 0.42f);

        glBegin(GL_LINE_STRIP);
            glVertex2d(50, 350); glVertex2d(50, 450); glVertex2d(250, 450);
        glEnd();

        glBegin(GL_LINE_STRIP);
            glVertex2d(50, 150); glVertex2d(50, 250); glVertex2d(250, 250);
        glEnd();

        glBegin(GL_LINE_STRIP);
            glVertex2d(450, 350); glVertex2d(450, 450); glVertex2d(650, 450);
        glEnd();

        glBegin(GL_LINE_STRIP);
            glVertex2d(450, 150); glVertex2d(450, 250); glVertex2d(650, 250);
        glEnd();

        printNames("Butler Albert", 100, 390, 0.0f, 0.0f, 0.0f);
        printNames("Mrs Smith", 505, 390, 0.0f, 0.0f, 0.0f);
        printNames("Ms Bell", 120, 190, 0.0f, 0.0f, 0.0f);
        printNames("Mr Miller", 510, 190, 0.0f, 0.0f, 0.0f);

        printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
        }

        else
        {
            if(!rightAnswer)
            {
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(policeDialogueWrong.lines[policeCountWrong], 25, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
            }
            else
            {
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(policeDialogueRight.lines[policeCountRight], 25, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
            }
        }
    }
}
