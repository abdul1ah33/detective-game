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

/* for character and collision testing
typedef enum {
    defaultCam = 0,
    policeCloseup = 1,
    butlerCloseup = 2,
    wifeCloseup = 3,
    millerCloseup = 4,
    bellCloseup = 5
    } cameraMode;

cameraMode status = defaultCam;

void keyboard(unsigned char key, int x, int y)
{
    float step = 0.15f;

    if(key == 27) exit(0); //esc

    if(status == 0) {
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
            if (fabsf(player.x - policeman.x) <= 1.5f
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
            if (moving && !isBlocked(nextX, nextZ, 0.5f)
                                     && nextX > 0 && nextX < 28
                                     && nextZ > 0 && nextZ < 18) {
            player.x = nextX;
            player.z = nextZ;
            player.yaw = nextYaw;
            }
    }
    else if(status != 0 && key == 'e') status = defaultCam;

    glutPostRedisplay();
}

/* */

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
    // other views are off for now
    // if (cameraGetMode() == CAM_ORBIT)  title = "ORBIT VIEW";
    // if (cameraGetMode() == CAM_PLAN)   title = "PLAN VIEW (top-down)";
    // if (cameraGetMode() == CAM_OFFICE) title = "OFFICE VIEW (close-up)";
    drawText(10, 20, title);
    glColor3f(0.9f, 0.9f, 0.9f);
    // drawText(10, 40, "1 = player   2 = orbit   3 = plan   4 = office   WASD = move   arrows = rotate/tilt   +/- = zoom   Esc = quit");
    drawText(10, 40, "WASD = move   E = interact   Esc = quit");
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

/* also me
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
/* */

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
    /* also for my tests
    switch(status)
    {
        case 0: gluLookAt(player.x, 9.0f, player.z + 6.0f,
                player.x, 1.2f, player.z, 0.0f, 1.0f, 0.0f); break;
        case 1: gluLookAt(policeman.x, 1.8f, policeman.z + 2, policeman.x, 1.8f, policeman.z, 0.0f, 1.0f, 0.0f);
                break;
        case 2: gluLookAt(butler.x - 2, 1.8f, butler.z, butler.x, 1.8f, butler.z, 0.0f, 1.0f, 0.0f);
                break;
        case 3: gluLookAt(wife.x, 1.8f, wife.z + 2, wife.x, 1.8f, wife.z, 0.0f, 1.0f, 0.0f);
                break;
        case 4: gluLookAt(miller.x + 2, 1.8f, miller.z, miller.x, 1.8f, miller.z, 0.0f, 1.0f, 0.0f);
                break;
        case 5: gluLookAt(bell.x, 1.8f, bell.z + 2, bell.x, 1.8f, bell.z, 0.0f, 1.0f, 0.0f);
                break;
    }
    /* */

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

    /* same here
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 700, 0, 700);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);

    for(int i = 0; i < 5; i++) {
        if(fabs(player.x - chars[i].x) <= 1.5
            && fabs(player.z - chars[i].z) <=1.5
            && status == 0)
        {
            drawSquare(320, 50, 120, 0.0f, 0.0f, 0.0f);
            printSome("Press [E] to interact", 320, 50, 1.0, 1.0, 1.0);
        }
    }

    switch(status)
    {
        case 1: printSome("Chief Jones:", 450, 390, 0.0f, 0.0f, 0.0f);
                printSome("Hello There", 450, 370, 0.0f, 0.0f, 0.0f);
                printSome("[E] to exit interaction", 450, 350, 0.0f, 0.0f, 0.0f);
                break;
        case 2: printSome("Butler Albert:", 450, 390, 0.0f, 0.0f, 0.0f);
                printSome("Welcome To The Game", 450, 370, 0.0f, 0.0f, 0.0f);
                printSome("[E] to exit interaction", 450, 350, 0.0f, 0.0f, 0.0f);
                break;
        case 3: printSome("Mrs. Smith:", 450, 390, 0.0f, 0.0f, 0.0f);
                printSome("This Is The Initial Character Test", 450, 370, 0.0f, 0.0f, 0.0f);
                printSome("[E] to exit interaction", 450, 350, 0.0f, 0.0f, 0.0f);
                break;
        case 4: printSome("Mr. Miller:", 450, 390, 0.0f, 0.0f, 0.0f);
                printSome("I Don't Know What Other Test Text To Add", 450, 370, 0.0f, 0.0f, 0.0f);
                printSome("[E] to exit interaction", 450, 350, 0.0f, 0.0f, 0.0f);
                break;
        case 5: printSome("Miss Bell:", 450, 390, 0.0f, 0.0f, 0.0f);
                printSome("Seeing My Ideas Come To Life Is Fun!", 450, 370, 0.0f, 0.0f, 0.0f);
                printSome("[E] to exit interaction", 450, 350, 0.0f, 0.0f, 0.0f);
                break;
    }

    glEnable(GL_DEPTH_TEST);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    /* */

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
        // other camera modes are off, player cam is the main one
        // case '1': cameraSetMode(CAM_PLAYER);      break;
        // case '2': cameraSetMode(CAM_ORBIT);       break;
        // case '3': cameraSetMode(CAM_PLAN);        break;
        // case '4': cameraSetMode(CAM_OFFICE);      break;
        // case '+':
        // case '=': cameraZoom(-1.0f);              break;
        // case '-': cameraZoom(1.0f);               break;
    }

    if (cameraGetMode() == CAM_PLAYER) {
        // W A S D: move the player,  E: talk to a character near you
        float step = 0.15f;

        if(key == 32)
        {
            switch(status){
            case 1:

                if(activeQuest == 0) {
                if(policeCount >= 12)
                {
                    status = defaultCam;
                    policeDialogue1.heard = true;
                    quests[0].currentStep = 1;
                    policeCount = 0;
                    glutPostRedisplay();
                    return;
                }
                policeCount++; }

                if(activeQuest == 5 && !rightAnswer) {
                if(policeCountWrong >= 2)
                {
                    status = defaultCam;
                    policeCountWrong = 0;
                    culpritChosen = false;
                    glutPostRedisplay();
                }
                policeCountWrong++; }

                if(activeQuest == 5 && rightAnswer) {
                if(policeCountRight >= 20)
                {
                    status = defaultCam;
                    policeCountRight = 0;
                    culpritChosen = true;
                    state = endScreen;
                    glutPostRedisplay();
                }
                policeCountRight++; }

            glutPostRedisplay(); break;

            case 2:
                if(butlerCount >= 34)
                {
                    status = defaultCam;
                    butlerCount = 0;

                    if (!butlerDialogue.heard) {
                        butlerDialogue.heard = true;
                        if (activeQuest == 2) {
                            quests[2].currentStep++;
                        }
                    }

                    glutPostRedisplay();
                    return;
                }
                butlerCount++;
                if (butlerCount == 27 && !wifeDialogue.heard)
                {
                    butlerCount = 34;
                }
                glutPostRedisplay(); break;

            case 3: if(wifeCount >= 33)
            {
                status = defaultCam;
                wifeCount = 0;

                if (!wifeDialogue.heard) {
                        wifeDialogue.heard = true;
                        if (activeQuest == 2) {
                            quests[2].currentStep++;
                        }
                    }

                glutPostRedisplay();
                return;
            }
            wifeCount++;
            glutPostRedisplay(); break;

            case 4: if(millerCount >= 24)
            {
                status = defaultCam;
                millerCount = 0;

                if (!millerDialogue.heard) {
                        millerDialogue.heard = true;
                        if (activeQuest == 2) {
                            quests[2].currentStep++;
                        }
                    }

                glutPostRedisplay();
                return;
            }
            millerCount++;
            glutPostRedisplay(); break;

            case 5: if(bellCount >= 36)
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
        }}

        if(status == 0) {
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
                    const WorldObject* obj = findNearby(player.x, player.z);
                    if(keypadOpen) { keypadOpen = false; break; }
                    if (obj != NULL && obj->name != NULL)
                    {
                        if(lampOn && (strcmp(obj->name, "Desk lamp") == 0)) { lampOn = false; break; }
                        if(!lampOn && (strcmp(obj->name, "Desk lamp") == 0)) { lampOn = true; break; }
                        objectInteraction(obj->name);
                    }
                    if (fabsf(player.x - policeman.x) <= 1.5f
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
                player.yaw = nextYaw;
            }
        }
        else if(status != 0 && key == 'e') status = defaultCam;
    }
    // } else {
    //     // W A S D: move the camera (orbit / plan / office views)
    //     switch (key) {
    //         case 'w': case 'W': cameraMove( 1, 0);    break;  // forward
    //         case 's': case 'S': cameraMove(-1, 0);    break;  // backward
    //         case 'a': case 'A': cameraMove(0, -1);    break;  // left
    //         case 'd': case 'D': cameraMove(0,  1);    break;  // right
    //     }
    // }
    glutPostRedisplay();
}

static void special(int key, int x, int y)
{
    if (hackActive) { hackSpecial(key, x, y); return; }

    // arrows only moved the other camera modes, off for now
    // switch (key) {
    //     case GLUT_KEY_LEFT:  cameraRotate(-5.0f); break;
    //     case GLUT_KEY_RIGHT: cameraRotate(5.0f);  break;
    //     case GLUT_KEY_UP:    cameraTilt(1.0f);    break;
    //     case GLUT_KEY_DOWN:  cameraTilt(-1.0f);   break;
    // }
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
