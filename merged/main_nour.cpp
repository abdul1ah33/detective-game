#include<GL/glut.h>
#include<math.h>

typedef enum {
    defaultCam = 0,
    policeCloseup = 1,
    butlerCloseup = 2,
    wifeCloseup = 3,
    millerCloseup = 4,
    bellCloseup = 5
    } cameraMode;

cameraMode status = defaultCam;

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

    glutPostRedisplay();
}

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

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    switch(status)
    {
        case 0: gluLookAt(player.x, 6.0f, player.z + 6.0f,
                player.x, 1.2f, player.z, 0.0f, 1.0f, 0.0f); break;
        case 1: gluLookAt(policeman.x, 1.8f, policeman.z + 2, policeman.x, 1.8f, policeman.z, 0.0f, 1.0f, 0.0f);
                break;
        case 2: gluLookAt(butler.x, 1.8f, butler.z + 2, butler.x, 1.8f, butler.z, 0.0f, 1.0f, 0.0f);
                break;
        case 3: gluLookAt(wife.x, 1.8f, wife.z + 2, wife.x, 1.8f, wife.z, 0.0f, 1.0f, 0.0f);
                break;
        case 4: gluLookAt(miller.x, 1.8f, miller.z + 2, miller.x, 1.8f, miller.z, 0.0f, 1.0f, 0.0f);
                break;
        case 5: gluLookAt(bell.x, 1.8f, bell.z + 2, bell.x, 1.8f, bell.z, 0.0f, 1.0f, 0.0f);
                break;
    }

    /* ground plane: a huge flat cube */
    glPushMatrix();
    glTranslatef(0.0f, -0.05f, 0.0f);   //sit just below y=0
    glScalef(20.0f, 0.1f, 20.0f);        //20×20 wide, 0.1 thick
    glColor3f(0.30f, 0.60f, 0.30f);
    glutSolidCube(1.0);
    glPopMatrix();

    if(status == 0) drawCharacter(&player);
    drawCharacter(&policeman);
    drawCharacter(&butler);
    drawCharacter(&wife);
    drawCharacter(&miller);
    drawCharacter(&bell);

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

    glutSwapBuffers();
}

void init3D(void)
{
    glClearColor(0.55f, 0.75f, 0.95f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 1.0, 1.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(700, 700);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("character test");

    init3D();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
