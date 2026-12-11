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
#include "world.h"

static int winW = 1000, winH = 650;

typedef struct {
    float r, g, b;
} Color;

typedef struct {
    float x, z;  //where the character is standing
    float yaw;   //which way the character is facing

    Color skin;
    Color shirt;
    Color pants;
    int hasHair;
    Color hair;
    Color shoes;

    int hairStyle;  //0 = short, 1 = long
    int hasHat;
    int hasJacket;
    int hasTie;
    int hasBadge;

    Color hat;
    Color jacket;
    Color tie;
    Color badge;
} Character;

Character player = {
    .x = 0.0f, .z = 0.0f, .yaw = 0.0f,
    .skin  = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 0, .hair  = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 1, .hasJacket = 1, .hasTie = 1, .hasBadge = 0,
    .hat = {0.8f, 0.6f, 0.07f}, .jacket = {0.8f, 0.6f, 0.07f}, .tie = {1.0f, 0.0f ,0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character policeman = {
    .x = 2.0f, .z = -2.0f, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.0f, 0.0, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 0, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 1, .hasJacket = 0, .hasTie = 1, .hasBadge = 1,
    .hat = {0.0f, 0.0f, 1.0f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {1.0f, 0.9f, 0.3f},
};

Character butler = {
    .x = -2.0f, .z = -2.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 1, .hair = {0.5f, 0.5f, 0.5f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 0, .hasJacket = 1, .hasTie = 1, .hasBadge = 0,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.7f, 0.0f, 0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character wife = {
    .x = -2.0f, .z = 2.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.8f, 0.25f, 0.75f}, .pants = {0.4f, 0.05f, 0.75f},
    .hasHair = 1, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.7f, 0.45f, 0.9f},
    .hairStyle = 1, .hasHat = 1, .hasJacket = 0, .hasTie = 0, .hasBadge = 1,
    .hat = {0.8f, 0.25f, 0.75f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {0.8f, 0.8f, 0.8f},
};

Character miller = {
    .x = 2.0f, .z = 2.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.8f, 0.8f, 0.8f},
    .hasHair = 1, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 0, .hasJacket = 1, .hasTie = 0, .hasBadge = 1,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {0.8f, 0.8f, 0.8f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {1.0f, 1.0f, 1.0f},
};

Character bell = {
    .x = 6.0f, .z = 2.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.7f, 0.0f, 0.0f}, .pants = {1.0f, 0.75f, 0.4f},
    .hasHair = 1, .hair = {0.3f, 0.2f, 0.0f}, .shoes = {0.7f, 0.0f, 0.0f},
    .hairStyle = 1, .hasHat = 0, .hasJacket = 1, .hasTie = 0, .hasBadge = 0,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {1.0f, 0.75f, 0.4f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character chars[] = {policeman, butler, wife, miller, bell};
char* inventory[10] = {};

/* some basic functions for quickly drawing shapes */
static void cubeAt(float x, float y, float z,
                   float sx, float sy, float sz, Color col)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glColor3f(col.r, col.g, col.b);
    glutSolidCube(1.0);
    glPopMatrix();
}

static void sphereAt(float x, float y, float z, float radius, Color col)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(col.r, col.g, col.b);
    glutSolidSphere(radius, 20, 20);
    glPopMatrix();
}

static void coneUpAt(float x, float y, float z,
                     float base, float height, Color col)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(-90, 1, 0, 0); //rotates the cone from pointing to +z to +y
    glColor3f(col.r, col.g, col.b);
    glutSolidCone(base, height, 16, 16);
    glPopMatrix();
}

static void drawArm(float side, Color col)
{
    glPushMatrix();
    glTranslatef(side * 0.27f, 1.6f, 0.0f);
    glTranslatef(0.0f, -0.4f, 0.0f);
    glScalef(0.1f, 0.8f, 0.3f);
    glColor3f(col.r, col.g, col.b);
    glutSolidCube(1.0);
    glPopMatrix();
}

static void drawLeg(float side, Color col)
{
    glPushMatrix();
    glTranslatef(side * 0.1f, 0.8f, 0.0f);
    glTranslatef(0.0f, -0.35f, 0.0f);
    glScalef(0.2f, 0.7f, 0.2f);
    glColor3f(col.r, col.g, col.b);
    glutSolidCube(1.0);
    glPopMatrix();
}

/* body proportions, assuming a human is 2 units tall: */
/* head (1.6 -> 2.0), body (0.8 -> 1.6), feet (0.0 -> 0.05) */

void drawCharacter(Character *c)
{
    glPushMatrix();
    glTranslatef(c->x, 0.0f, c->z);
    glRotatef(c->yaw, 0.0f, 1.0f, 0.0f);

    /* head */
    sphereAt(0.0f, 1.8f, 0.0f, 0.2f, c->skin);

    /* body */
    cubeAt(0.0f, 1.2f, 0.0f, 0.4f, 0.8f, 0.3f, c->shirt);

     /* arms */
    if(c->hasJacket) //if the character is wearing a jacket, arm color should match it
    {
        drawArm(+1.0f, c->jacket);
        drawArm(-1.0f, c->jacket);
    } else {
        drawArm(+1.0f, c->shirt);
        drawArm(-1.0f, c->shirt);
    }

    /* hands */
    cubeAt(-0.27f, 0.75f, 0.0f, 0.1f, 0.1f, 0.2f, c->skin);
    cubeAt( 0.27f, 0.75f, 0.0f, 0.1f, 0.1f, 0.2f, c->skin);

    /* legs */
    drawLeg(+1.0f, c->pants);
    drawLeg(-1.0f, c->pants);

    /* feet */
    cubeAt(-0.1f, 0.05f, 0.1f, 0.2f, 0.1f, 0.4f, c->shoes);
    cubeAt( 0.1f, 0.05f, 0.1f, 0.2f, 0.1f, 0.4f, c->shoes);

    /* eyes */
    Color eye = {0.0f, 0.0f, 0.0f};
    sphereAt(-0.07f, 1.85f, 0.19f, 0.035f, eye);
    sphereAt( 0.07f, 1.85f, 0.19f, 0.035f, eye);

    /* hair */
    if (c->hasHair) {
        Color hair = c->hair;
        switch (c->hairStyle) {
            case 0:  /* short hair */
                sphereAt(0.0f, 1.87f, -0.04f, 0.21f, hair);
                break;

            case 1:  /* long hair: cap + bangs + side locks */
                sphereAt(0.0f, 1.87f, -0.04f, 0.21f, hair);      /* cap */
                /* side locks hanging down */
                cubeAt(-0.22f, 1.72f, -0.02f, 0.05f, 0.30f, 0.30f, hair);
                cubeAt( 0.22f, 1.72f, -0.02f, 0.05f, 0.30f, 0.30f, hair);
                /* bangs at the front */
                cubeAt(0.00f, 1.95f, 0.21f, 0.30f, 0.06f, 0.04f, hair);
                /* the rest hanging back */
                cubeAt(0.0f, 1.6f, -0.22f, 0.4f, 0.5f, 0.05f, hair);
                break;
        }
    }

    /* hat */
    if(c->hasHat) {
        cubeAt(0.0f, 1.95f, 0.0f, 0.4f, 0.05f, 0.4f, c->hat);  //brim
        cubeAt(0.0f, 2.05f, 0.0f, 0.3f, 0.2f, 0.3f, c->hat);  //top
    }

    /* jacket */
    if(c->hasJacket) {
    cubeAt(-0.16f, 1.2f, 0.15f, 0.1f, 0.85f, 0.1f, c->jacket);
    cubeAt( 0.16f, 1.2f, 0.15f, 0.1f, 0.85f, 0.1f, c->jacket);
    cubeAt( 0.2f, 1.56f, 0.0f, 0.15f, 0.1f, 0.2f, c->jacket);
    cubeAt(-0.2f, 1.56f, 0.0f, 0.15f, 0.1f, 0.2f, c->jacket);
    cubeAt( 0.0f, 1.2f, -0.15f, 0.4f, 0.85f, 0.01f, c->jacket);
    }

    /* tie */
    if(c->hasTie) {
    cubeAt(0.0f, 1.3f, 0.17f, 0.1f, 0.6f, 0.01f, c->tie);   //the tie itself
    cubeAt(0.0f, 1.6f, 0.18f, 0.08f, 0.05f, 0.01f, c->tie); //a tie knot
    }

    /* badge */
    if(c->hasBadge){
        cubeAt(0.1f, 1.5f, 0.2f, 0.07f, 0.07f, 0.01f, c->badge);
    }

    glPopMatrix();
}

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
    drawWorld();          // furniture, plants, crime scene (see world.cpp)

    drawCharacter(&player);
    drawCharacter(&policeman);
    drawCharacter(&butler);
    drawCharacter(&wife);
    drawCharacter(&miller);
    drawCharacter(&bell);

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

/*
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
*/

int status = 0;

void keyboard(unsigned char key, int x, int y)
{
    float step = 0.15f;

    if(key == 27) exit(0); //esc

    if(status == 0) {
    switch (key) {
    case 'w': case 'W': player.z -= step; player.yaw = 180.0f; break;
    case 's': case 'S': player.z += step; player.yaw =   0.0f; break;
    case 'a': case 'A': player.x -= step; player.yaw = 270.0f; break;
    case 'd': case 'D': player.x += step; player.yaw =  90.0f; break;
    case '1': cameraSetMode(CAM_ORBIT);       break;
    case '2': cameraSetMode(CAM_PLAN);        break;
    case '3': cameraSetMode(CAM_OFFICE);      break;
    case '+':
    case '=': cameraZoom(-1.0f);              break;
    case '-': cameraZoom(1.0f);               break;
    }
    }
    /*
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
    }
    else if(status != 0 && key == 'e') status = defaultCam;
*/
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
