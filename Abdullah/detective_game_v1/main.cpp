/*
 * Detective Game : the building structure
 *
 * Files so far:
 *   main.cpp    - window, input, the main draw loop      (this file)
 *   shapes.*    - basic shapes (drawBox)
 *   house.*     - rooms + walls of the mansion
 *   camera.*    - where we look from
 *
 * Controls:
 *   1 / 2        orbit view / plan (top-down) view
 *   Left/Right   rotate around the house   (orbit view)
 *   Up/Down      camera higher / lower     (orbit view)
 *   + / -        zoom in / out             (orbit view)
 *   Esc          quit
 */

#include <GL/glut.h>
#include <cstdlib>
#include "camera.h"
#include "house.h"
#include "furniture.h"
#include "crime_scene.h"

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
    const char *title = "ORBIT VIEW";
    if (cameraGetMode() == CAM_PLAN)   title = "PLAN VIEW (top-down)";
    if (cameraGetMode() == CAM_OFFICE) title = "OFFICE VIEW (close-up)";
    drawText(10, 20, title);
    glColor3f(0.9f, 0.9f, 0.9f);
    drawText(10, 40, "1 = orbit   2 = plan   3 = office   WASD = move   arrows = rotate/tilt   +/- = zoom   Esc = quit");
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

/* ---------- GLUT callbacks ---------- */

static void display()
{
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
    drawOfficeFurniture();
    drawCrimeScene();
    drawRoomLabels();

    // 5) text overlay
    drawHelp();

    glutSwapBuffers();
}

static void reshape(int w, int h)
{
    winW = w;
    winH = (h > 0) ? h : 1;
    glViewport(0, 0, winW, winH);
}

static void keyboard(unsigned char key, int, int)
{
    switch (key) {
        case 27:  exit(0);                        break;  // Esc : tbh idk why esc is 27
        case '1': cameraSetMode(CAM_ORBIT);       break;
        case '2': cameraSetMode(CAM_PLAN);        break;
        case '3': cameraSetMode(CAM_OFFICE);      break;
        case '+':
        case '=': cameraZoom(-1.0f);              break;
        case '-': cameraZoom(1.0f);               break;
        case 'w': case 'W': cameraMove( 1, 0);    break;  // forward
        case 's': case 'S': cameraMove(-1, 0);    break;  // backward
        case 'a': case 'A': cameraMove(0, -1);    break;  // left
        case 'd': case 'D': cameraMove(0,  1);    break;  // right
    }
    glutPostRedisplay();
}

static void special(int key, int, int)
{
    switch (key) {
        case GLUT_KEY_LEFT:  cameraRotate(-5.0f); break;
        case GLUT_KEY_RIGHT: cameraRotate(5.0f);  break;
        case GLUT_KEY_UP:    cameraTilt(1.0f);    break;
        case GLUT_KEY_DOWN:  cameraTilt(-1.0f);   break;
    }
    glutPostRedisplay();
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

    initGL();
    glutMainLoop();
    return EXIT_SUCCESS;
}
