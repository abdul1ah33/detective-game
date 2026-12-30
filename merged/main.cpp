/*
 * Detective Game : the building structure
 *
 * Files so far:
 *   main.cpp        - window, input, the main draw loop      (this file)
 *   shapes.*        - basic shapes (drawBox, drawSphere, drawCylinder)
 *   house.*         - rooms + walls of the mansion
 *   wall_decor.*    - bricks and wallpaper on the walls
 *   floor_decor.*   - wooden floor of the office
 *   furniture.*     - desk, chair, computer, bookshelf, plants, kitchen
 *   crime_scene.*   - chalk outline + broken window
 *   world.*         - the table with every object's position
 *   characters.*    - the player and the other characters
 *   camera.*        - where we look from
 *
 * Controls:
 *   W A S D        move the player
 *   E              talk to a character near you / leave the talk
 *   Esc            quit
 *   (the 1-4 camera switch, arrows and +/- are commented out, player cam only)
 */

#include <GL/glut.h>
#include <cstdlib>
#include<math.h>
#include<string>
#include "camera.h"
#include "house.h"
#include "world.h"
#include "characters.h"
#include "quests.h"
#include "hack_game.h"
#include "safe.h"
#include "office.h"
#include "main_menu.h"
#include "end_screen.h"

static int winW = 1000, winH = 650;

/* ---------- 2D text on top of the 3D scene ---------- */

static void drawText(float x, float y, const char *s)
{
    glRasterPos2f(x, y);
    for (; *s; s++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *s);
}

static void drawHelp()
{
    // switch to a flat 2D projection measured in pixels (0,0 = top-left)
    // to put el kalam el hykon maktob fo2
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, winW, winH, 0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glColor3f(1, 1, 0.6f);
    const char *title = "PLAYER VIEW";
    drawText(10, 20, title);
    glColor3f(0.9f, 0.9f, 0.9f);
    drawText(750, 20, "WASD = move   E = interact   Esc = quit");
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

/* text helpers */
void printSome(char *str, int x, int y, float r, float g, float b)
{
    glColor3f(r, g, b);
    glRasterPos2d(x, y);
    for(int i=0; i<strlen(str); i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, str[i]);
}

void drawSquare(float x, float y, float len, float r, float g, float b) //draw a background to make reading text easier
{
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2d(x-10, y-10);
        glVertex2d(x+len, y-10);
        glVertex2d(x+len, y+15);
        glVertex2d(x-10, y+15);
    glEnd();
}

/* ---------- GLUT callbacks ---------- */

static void display()
{
    if (hackActive) { hackDisplay(); return; }   // laptop hacking mini-game takes over
    if (state == 0) { displayMainMenu(); return; }
    if (state == endScreen) { drawEndScreen(); glutSwapBuffers(); return; }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 1) projection: 7asset el rakam da 7lw
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(55.0, (double)winW / winH, 0.1, 200.0);

    // 2) camera
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    cameraApply();

    // 3) light - set AFTER the camera so it stays fixed in the world
    GLfloat lightPos[] = { 0.3f, 1.0f, 0.5f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    // 4) the world
    drawHouse();
    drawWorld();          // furniture, plants, crime scene (see world.cpp)
    //drawRoomLabels();

    // the characters
    if(status == 0) drawCharacter(&player);   // hide the player in a close-up
    for(int i = 0; i < 5; i++)
    {
        drawCharacter(&chars[i]);
    }

    // 5) text overlay
    drawHelp();

    // text: "Press [E]" + what the characters say
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 700, 0, 700);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    /* if the player is close to an npc or an objet, print this text */
    for(int i = 0; i < 5; i++) {
        if(fabs(player.x - chars[i].x) <= 1.5
            && fabs(player.z - chars[i].z) <=1.5
            && status == 0)
        {
            drawSquare(320, 50, 100, 0.0f, 0.0f, 0.0f);
            printSome("Press [E] to interact", 320, 50, 1.0, 1.0, 1.0);
        }
    }

    if(findNearby(player.x, player.z) != 0)
    {
        drawSquare(320, 50, 100, 0.0f, 0.0f, 0.0f);
        printSome("Press [E] to interact", 320, 50, 1.0, 1.0, 1.0);
    }

    questLogic();
    printObjective();
    printObject();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glutSwapBuffers();
}

static void reshape(int w, int h)
{
    winW = w;
    winH = (h > 0) ? h : 1;
    glViewport(0, 0, winW, winH);
}

static void keyboard(unsigned char key, int x, int y)
{
    if (hackActive) { hackKeyboard(key, x, y); return; }

    switch (key) {
        case 27:  exit(0);                        break;  // Esc : tbh idk why esc is 27
    }

    if (cameraGetMode() == CAM_PLAYER) {
        // W A S D: move the player,  E: talk to a character near you
        float step = 0.15f;

        if(key == 32)
        {
            switch(status){
            case 1:
                if(activeQuest == 0) {
                    if(policeCount >= 12)   //reaching the last line of dialogue
                    {
                        status = defaultCam;    //reset the camera
                        policeDialogue1.heard = true;
                        quests[0].currentStep = 1;  //advance the quest
                        policeCount = 0;
                        glutPostRedisplay();
                        return;
                    }
                    policeCount++;  //pressing space while in the policeman closeup camera advances advances the dialogue
                }

                if(activeQuest == 5 && !rightAnswer) {
                    if(policeCountWrong >= 2)
                    {
                        status = defaultCam;
                        policeCountWrong = 0;
                        culpritChosen = false;
                        glutPostRedisplay();
                    }
                    policeCountWrong++;
                }

                if(activeQuest == 5 && rightAnswer) {
                    if(policeCountRight >= 20)
                    {
                        status = defaultCam;
                        policeCountRight = 0;
                        culpritChosen = true;
                        state = endScreen;      //choosing the correct culprit and reaching the last line of dialogue sends the player to the end screen
                        glutPostRedisplay();
                    }
                    policeCountRight++;
                }

            glutPostRedisplay(); break;

            case 2:
                if(butlerCount >= 34)
                {
                    status = defaultCam;
                    butlerCount = 0;

                    if(!butlerDialogue.heard) {    //if this is the first interaction, set the flag and advance the quest
                        butlerDialogue.heard = true;
                        if(activeQuest == 2) {
                            quests[2].currentStep++;
                        }
                    }

                    glutPostRedisplay();
                    return;
                }
                butlerCount++;
                if(butlerCount == 27 && !wifeDialogue.heard)   //skips some lines of dialogue because the player doesn't have the context to initiate them
                {
                    butlerCount = 34;
                }
                glutPostRedisplay(); break;

            case 3:
                if(wifeCount >= 33)
                {
                    status = defaultCam;
                    wifeCount = 0;

                    if(!wifeDialogue.heard) {
                        wifeDialogue.heard = true;
                            if(activeQuest == 2) {
                                quests[2].currentStep++;
                            }
                    }

                    glutPostRedisplay();
                    return;
                }
                wifeCount++;
                glutPostRedisplay(); break;

            case 4:
                if(millerCount >= 24)
                {
                    status = defaultCam;
                    millerCount = 0;

                    if(!millerDialogue.heard) {
                        millerDialogue.heard = true;
                        if(activeQuest == 2) {
                            quests[2].currentStep++;
                        }
                    }
                    glutPostRedisplay();
                    return;
                }
                millerCount++;
                glutPostRedisplay(); break;

            case 5:
                if(bellCount >= 36)
                {
                    status = defaultCam;
                    bellCount = 0;

                    if (!bellDialogue.heard) {
                        bellDialogue.heard = true;
                        if (activeQuest == 2) {
                            quests[2].currentStep++;
                        }
                    }
                    glutPostRedisplay();
                    return;
                }
                bellCount++;
                glutPostRedisplay(); break;
            }
        }

        if(status == 0) {   //player movement only happens in the default camera mode
            float nextX = player.x;
            float nextZ = player.z;
            float nextYaw = player.yaw;
            bool moving = false;

            switch (key) {
                case 'w': case 'W': nextZ -= step; nextYaw = 180.0f; moving = true; break;
                case 's': case 'S': nextZ += step; nextYaw =   0.0f; moving = true; break;
                case 'a': case 'A': nextX -= step; nextYaw = 270.0f; moving = true; break;
                case 'd': case 'D': nextX += step; nextYaw =  90.0f; moving = true; break;
                case 'e': case 'E':
                    const WorldObject* obj = findNearby(player.x, player.z);    //e finds the nearest object
                    if(keypadOpen) { keypadOpen = false; break; }   //e closes the keypad when it's open
                    if (obj != NULL && obj->name != NULL)
                    {
                        if(lampOn && (strcmp(obj->name, "Desk lamp") == 0)) { lampOn = false; break; }  //e turns on or off the lamp
                        if(!lampOn && (strcmp(obj->name, "Desk lamp") == 0)) {
                                lampOn = true;
                                if(!interactions[13].interacted && activeQuest != 0)
                                {
                                    quests[3].currentStep++;
                                    interactions[13].interacted = true;
                                }
                                break;
                        }
                        objectInteraction(obj->name);   //otherwise print the interaction text
                    }
                    if (fabsf(player.x - policeman.x) <= 1.5f   //e changes camera mode when near an npc
                        && fabsf(player.z - policeman.z) <= 1.5f) {
                            status = policeCloseup;
                    }
                    else if(fabsf(player.x - butler.x) <= 1.5f
                            && fabsf(player.z - butler.z) <= 1.5f) {
                                status = butlerCloseup;
                    }
                    else if(fabsf(player.x - wife.x) <= 1.5f
                            && fabsf(player.z - wife.z) <= 1.5f) {
                                status = wifeCloseup;
                    }
                    else if(fabsf(player.x - miller.x) <= 1.5f
                            && fabsf(player.z - miller.z) <= 1.5f) {
                                status = millerCloseup;
                    }
                    else if(fabsf(player.x - bell.x) <= 1.5f
                            && fabsf(player.z - bell.z) <= 1.5f) {
                                status = bellCloseup;
                    }
                break;
            }
            if (moving && !keypadOpen && !isBlocked(nextX, nextZ, 0.25f)
                                     && nextX > 0 && nextX < 28
                                     && nextZ > 0 && nextZ < 18) {
                player.x = nextX;
                player.z = nextZ;
                player.yaw = nextYaw;   //only apply movement if there are no obstacles or overlay screens, and the player is within the map boundary
            }
        }
        else if(status != 0 && key == 'e') status = defaultCam; //e closes any dialogue mode
    }
    glutPostRedisplay();
}

static void special(int key, int x, int y)
{
    if (hackActive) { hackSpecial(key, x, y); return; }
    glutPostRedisplay();
}

void mouse(int btn, int mouseState, int x, int y)
{
    if(state == 0)
    {
        menuMouse(btn, mouseState, x, y);
        return;
    }
    if(keypadOpen && !safeOpen)
    {
        mouseKeypad(btn, mouseState, x, y);
        return;
    }
    selectCulprit(btn, mouseState, x, y);
}

/* ---------- OpenGL setup ---------- */

static void initGL()
{
    glClearColor(0.10f, 0.12f, 0.18f, 1.0f);   // night-blue sky (background color mo2akat)
    glEnable(GL_DEPTH_TEST);                   // nearer things hide farther things

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);

    GLfloat ambient[] = { 0.35f, 0.35f, 0.35f, 1.0f };  // light that reaches everything
    GLfloat diffuse[] = { 0.75f, 0.75f, 0.70f, 1.0f };  // light from the light direction,
                                                        // I remembered you Marwan while getting confused from this part
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitWindowSize(winW, winH);
    glutInitWindowPosition(50, 50);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutCreateWindow("Detective Game - Step 1: Building");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutTimerFunc(10, Timer, 0);
    glutMouseFunc(mouse);
    glutPassiveMotionFunc(passiveMouse);

    initGL();
    glutMainLoop();
    return EXIT_SUCCESS;
}
