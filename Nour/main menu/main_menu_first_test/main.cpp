#include<GL/glut.h>

typedef enum {
    mainMenu = 0,
    playing = 1,
    endScreen = 2
} gameState;

gameState state = mainMenu;
bool hover1 = false;
bool hover2 = false;
int phyWidth = 700;
int phyHeight = 700;

void passiveMouse(int x, int y)
{
    float logX = 1.0 * x * 100 / phyWidth;
    float logY = 1.0 * (phyHeight - y) * 100 / phyHeight;

    if (state == mainMenu
        && logX > 37 && logX < 55
        && logY > 45 && logY < 55)
    {
        hover1 = true;
    } else {
        hover1 = false;
    }

    if (state == mainMenu
        && logX > 42 && logX < 52
        && logY > 35 && logY < 45)
    {
        hover2 = true;
    } else {
        hover2 = false;
    }

    glutPostRedisplay();
}

void mouse(int btn, int mouseState, int x, int y)
{
    if (btn == GLUT_LEFT_BUTTON && mouseState == GLUT_DOWN)
    {
        float logX = 1.0 * x * 100 / phyWidth;
        float logY = 1.0 * (phyHeight - y) * 100 / phyHeight;

        if (state == mainMenu)
        {
            if (logX > 37 && logX < 55 && logY > 45 && logY < 55) {
                state = playing;
            }
            else if (logX > 42 && logX < 52 && logY > 35 && logY < 45) {
                exit(0);
            }
        }
    }
}

void printSome(char *str, int x, int y, float r, float g, float b)
{
    glColor3f(r, g, b);
    glRasterPos2d(x, y);
    for(int i=0; i<strlen(str); i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, str[i]);
}

void drawMainMenu(void)
{
    glDisable(GL_DEPTH_TEST);   /* menu is 2D overlay — no depth fighting */

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 100, 0, 100);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    /* Hover highlights — drawn FIRST, text will paint over them */
    if (hover1) {
        glColor3f(0.0f, 0.0f, 1.0f);
        glBegin(GL_QUADS);
            glVertex2f(37, 45);
            glVertex2f(55, 45);
            glVertex2f(55, 55);
            glVertex2f(37, 55);
        glEnd();
    }

    if (hover2) {
        glColor3f(0.0f, 0.6f, 0.0f);
        glBegin(GL_QUADS);
            glVertex2f(42, 35);
            glVertex2f(52, 35);
            glVertex2f(52, 45);
            glVertex2f(42, 45);
        glEnd();
    }

    /* Text — drawn AFTER highlights, always on top now */
    printSome("The Adventures of Sherlock Moriarty 1", 32, 70, 1.0f, 1.0f, 1.0f);
    printSome("Press Start to begin", 32, 65, 1.0f, 1.0f, 1.0f);
    printSome("Start Game", 43, 49, 1.0f, 1.0f, 1.0f);
    printSome("Quit", 45, 39, 1.0f, 1.0f, 1.0f);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);    /* restore for next frame's 3D */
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

void display(void)
{
    /* 1) pick background color based on state, BEFORE glClear */
    if (state == mainMenu) {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);   /* black for menu */
    } else {
        glClearColor(0.55f, 0.75f, 0.95f, 1.0f); /* sky blue for game */
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    if (state == mainMenu) {
        drawMainMenu();
    }
    else if (state == playing) {
        /* ground */
        glPushMatrix();
        glTranslatef(0.0f, -0.05f, 0.0f);
        glScalef(20.0f, 0.1f, 20.0f);
        glColor3f(0.30f, 0.60f, 0.30f);
        glutSolidCube(1.0);
        glPopMatrix();
    }
    else if (state == endScreen) {
        /* end screen drawing */
    }

    glutSwapBuffers();   /* one swap, always, at the end */
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(700, 700);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("main menu test");

    init3D();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutPassiveMotionFunc(passiveMouse);

    glutMainLoop();
    return 0;
}
