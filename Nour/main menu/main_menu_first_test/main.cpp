#include<GL/glut.h>
#include<math.h>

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
        && logX > 11 && logX < 27
        && logY > 46 && logY < 53)
    {
        hover1 = true;
    } else {
        hover1 = false;
    }

    if (state == mainMenu
        && logX > 11 && logX < 27
        && logY > 35 && logY < 41)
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
            if (logX > 11 && logX < 27 && logY > 46 && logY < 53) {
                state = playing;
            }
            else if (logX > 11 && logX < 27 && logY > 35 && logY < 41) {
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

void printerText(char *str, int x, int y, float r, float g, float b)
{
    glColor3f(r, g, b);
    glRasterPos2d(x, y);
    for(int i=0; i<strlen(str); i++)
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_10, str[i]);
}

void drawCircle(float cx, float cy, float r, int num_segments, float red, float g, float b)
{
    glColor3f(red, g, b);
    glBegin(GL_POLYGON);
        for(int i=0; i<num_segments; i++)
        {
            float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);
            float x = r * cosf(theta);
            float y = r * sinf(theta);
            glVertex2f(x+cx, y+cy);
        }
    glEnd();
}

void transparentCircle(float cx, float cy, float r, int seg, float red, float green, float blue)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(red, green, blue, 0.09);

    glBegin(GL_POLYGON);
        for(int i=0; i<seg; i++)
        {
            float theta = 2.0f * 3.1415926f * float(i) / float(seg);
            float x = r * cosf(theta);
            float y = r * sinf(theta);
            glVertex2f(x+cx, y+cy);
        }
    glEnd();
    glDisable(GL_BLEND);
}

void hollowCircle(float cx, float cy, float r, int num_segments, float red, float g, float b)
{
    glColor3f(red, g, b);
    glBegin(GL_LINE_LOOP);
        for(int i=0; i<num_segments; i++)
        {
            float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);
            float x = r * cosf(theta);
            float y = r * sinf(theta);
            glVertex2f(x+cx, y+cy);
        }
    glEnd();
}

void drawStickyNotes(void)
{
    glColor3f(0.53f, 0.41f, 0.2f); //bottom left brown
    glBegin(GL_QUADS);
        glVertex2d(39, 34);
        glVertex2d(53, 34);
        glVertex2d(53, 54);
        glVertex2d(39, 54);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(39, 34); glVertex2d(53, 34); glVertex2d(53, 54); glVertex2d(39, 54);
    glEnd();
    printerText("Case File #26", 41, 51, 0.0, 0.0, 0.0);
    glColor3f(0.5, 0.5, 0.5);
    glLineWidth(1.7);
    glBegin(GL_LINES);
        glVertex2d(41, 49); glVertex2d(45, 49);
        glVertex2d(41, 48); glVertex2d(45, 48);
        glVertex2d(41, 47); glVertex2d(45, 47);
        glVertex2d(41, 46); glVertex2d(45, 46);
        glVertex2d(41, 44); glVertex2d(51, 44);
        glVertex2d(41, 43); glVertex2d(51, 43);
        glVertex2d(41, 42); glVertex2d(51, 42);
        glVertex2d(41, 41); glVertex2d(51, 41);
        glVertex2d(41, 39); glVertex2d(45, 39); glVertex2d(47, 39); glVertex2d(51, 39);
        glVertex2d(41, 38); glVertex2d(45, 38); glVertex2d(47, 38); glVertex2d(51, 38);
        glVertex2d(41, 37); glVertex2d(45, 37); glVertex2d(47, 37); glVertex2d(51, 37);
        glVertex2d(41, 36); glVertex2d(45, 36); glVertex2d(47, 36); glVertex2d(51, 36);
    glEnd();

    glLineWidth(2.0);
    glColor3f(0.53f, 0.41f, 0.2f); //top right brown
    glBegin(GL_QUADS);
        glVertex2d(68, 65);
        glVertex2d(98, 65);
        glVertex2d(98, 85);
        glVertex2d(68, 85);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(68, 65); glVertex2d(98, 65); glVertex2d(98, 85); glVertex2d(68, 85);
    glEnd();
    printerText("POLICE REPORT ON INCIDENT #1507", 70, 82, 0.0, 0.0, 0.0);

    glColor3f(0.5, 0.5, 0.5);
    glLineWidth(1.7);
    glBegin(GL_LINES);
        glVertex2d(70, 80); glVertex2d(77, 80); glVertex2d(79, 80); glVertex2d(96, 80);
        glVertex2d(70, 79); glVertex2d(77, 79); glVertex2d(79, 79); glVertex2d(96, 79);
        glVertex2d(70, 78); glVertex2d(77, 78); glVertex2d(79, 78); glVertex2d(96, 78);
        glVertex2d(70, 77); glVertex2d(77, 77); glVertex2d(79, 77); glVertex2d(96, 77);
        glVertex2d(70, 76); glVertex2d(77, 76); glVertex2d(79, 76); glVertex2d(96, 76);
        glVertex2d(70, 74); glVertex2d(82, 74); glVertex2d(84, 74); glVertex2d(96, 74);
        glVertex2d(70, 73); glVertex2d(82, 73); glVertex2d(84, 73); glVertex2d(96, 73);
        glVertex2d(70, 72); glVertex2d(82, 72); glVertex2d(84, 72); glVertex2d(96, 72);
        glVertex2d(70, 71); glVertex2d(82, 71); glVertex2d(84, 71); glVertex2d(96, 71);
        glVertex2d(70, 70); glVertex2d(82, 70); glVertex2d(84, 70); glVertex2d(96, 70);
        glVertex2d(70, 68); glVertex2d(96, 68);
        glVertex2d(70, 67); glVertex2d(96, 67);
    glEnd();

    glLineWidth(2.0);
    glColor3f(0.36, 0.38, 0.24); //top left green
    glBegin(GL_QUADS);
        glVertex2d(41, 60);
        glVertex2d(61, 60);
        glVertex2d(61, 78);
        glVertex2d(41, 78);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(41, 60); glVertex2d(61, 60); glVertex2d(61, 78); glVertex2d(41, 78);
    glEnd();
    printerText("Investigative Thinking and", 42, 76, 0.0, 0.0, 0.0);
    printerText("Creativity: An Empirical Study", 42, 74, 0.0, 0.0, 0.0);
    printerText("of Police Detectives in", 42, 72, 0.0, 0.0, 0.0);
    printerText("Norway", 42, 70, 0.0, 0.0, 0.0);
    printerText("Published On: ResearchGate", 42, 66, 0.0, 0.0, 0.0);
    printerText("The Four Thinking Styles", 42, 62, 0.0, 0.0, 0.0);

    glColor3f(0.36, 0.38, 0.24); //bottom right green
    glBegin(GL_QUADS);
        glVertex2d(75, 36);
        glVertex2d(95, 36);
        glVertex2d(95, 60);
        glVertex2d(75, 60);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(75, 36); glVertex2d(95, 36); glVertex2d(95, 60); glVertex2d(75, 60);
    glEnd();
    printerText("BREAKING NEWS!", 79, 57, 0.0, 0.0, 0.0);

    glLineWidth(4.0);
    glBegin(GL_LINES);
        glVertex2d(76, 56); glVertex2d(94, 56);
    glEnd();

    glColor3f(0.5, 0.5, 0.5);
    glLineWidth(1.7);
    glBegin(GL_LINES);
        glVertex2d(77, 55); glVertex2d(93, 55);
        glVertex2d(77, 54); glVertex2d(93, 54);
        glVertex2d(77, 53); glVertex2d(93, 53);
        glVertex2d(77, 52); glVertex2d(93, 52);
        glVertex2d(77, 51); glVertex2d(93, 51);
        glVertex2d(77, 49); glVertex2d(84, 49);
        glVertex2d(77, 48); glVertex2d(84, 48);
        glVertex2d(77, 47); glVertex2d(84, 47);
        glVertex2d(77, 46); glVertex2d(84, 46);
        glVertex2d(77, 45); glVertex2d(84, 45);
        glVertex2d(77, 43); glVertex2d(84, 43); glVertex2d(86, 43); glVertex2d(93, 43);
        glVertex2d(77, 42); glVertex2d(84, 42); glVertex2d(86, 42); glVertex2d(93, 42);
        glVertex2d(77, 41); glVertex2d(84, 41); glVertex2d(86, 41); glVertex2d(93, 41);
        glVertex2d(77, 40); glVertex2d(84, 40); glVertex2d(86, 40); glVertex2d(93, 40);
        glVertex2d(77, 39); glVertex2d(84, 39); glVertex2d(86, 39); glVertex2d(93, 39);
    glEnd();

    glLineWidth(2.0);
    glColor3f(0.53f, 0.41f, 0.2f); //middle brown
    glBegin(GL_QUADS);
        glVertex2d(65, 47);
        glVertex2d(80, 47);
        glVertex2d(80, 57);
        glVertex2d(65, 57);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(65, 47); glVertex2d(80, 47); glVertex2d(80, 57); glVertex2d(65, 57);
    glEnd();

    glColor3f(0.85f, 0.66f, 0.34f);
    glBegin(GL_QUADS);
        glVertex2d(66, 48);
        glVertex2d(79, 48);
        glVertex2d(79, 56);
        glVertex2d(66, 56);
    glEnd();

    glColor3f(0.18f, 0.13f, 0.05f);
    glBegin(GL_QUADS);
        glVertex2d(69, 48);
        glVertex2d(76, 48);
        glVertex2d(76, 52);
        glVertex2d(69, 52);
    glEnd();

    glColor3f(0.54, 0.23, 0.12);
    glBegin(GL_QUADS);
        glVertex2d(71, 48);
        glVertex2d(73, 48);
        glVertex2d(73, 50);
        glVertex2d(71, 50);
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2d(76, 52); glVertex2d(69, 52); glVertex2d(72.5, 55);
    glEnd();

    glColor3f(0.97, 0.9, 0.22); //bottom left yellow
    glBegin(GL_QUADS);
        glVertex2d(55, 38);
        glVertex2d(66, 38);
        glVertex2d(66, 45);
        glVertex2d(55, 45);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(55, 38); glVertex2d(66, 38); glVertex2d(66, 45); glVertex2d(55, 45);
    glEnd();
    printSome("Why?", 58, 41, 0.0, 0.0, 0.0);

    glColor3f(0.97, 0.9, 0.22); //bottom right yellow
    glBegin(GL_QUADS);
        glVertex2d(92, 33);
        glVertex2d(103, 33);
        glVertex2d(103, 40);
        glVertex2d(92, 40);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(92, 33); glVertex2d(103, 33); glVertex2d(103, 40); glVertex2d(92, 40);
    glEnd();
    printSome("210983", 94, 36, 0.0, 0.0, 0.0);

    glColor3f(0.97, 0.9, 0.22); //top right yellow
    glBegin(GL_QUADS);
        glVertex2d(77, 59);
        glVertex2d(88, 59);
        glVertex2d(88, 66);
        glVertex2d(77, 66);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(77, 59); glVertex2d(88, 59); glVertex2d(88, 66); glVertex2d(77, 66);
    glEnd();
    printSome("Cover-up?", 78, 62, 0.0, 0.0, 0.0);

    glColor3f(0.97, 0.9, 0.22); //top left yellow
    glBegin(GL_QUADS);
        glVertex2d(47, 75);
        glVertex2d(58, 75);
        glVertex2d(58, 82);
        glVertex2d(47, 82);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(47, 75); glVertex2d(58, 75); glVertex2d(58, 82); glVertex2d(47, 82);
    glEnd();
    printSome("Method?", 49, 78, 0.0, 0.0, 0.0);

    /* the red lines connecting everything */
    glColor3f(0.5, 0.0, 0.0);
    glBegin(GL_LINE_STRIP);
        glVertex2d(58, 62); glVertex2d(52, 81); glVertex2d(83, 84); glVertex2d(82, 65);
    glEnd();

    glBegin(GL_LINE_STRIP);
        glVertex2d(97, 39); glVertex2d(72, 56); glVertex2d(46, 53); glVertex2d(60, 44); glVertex2d(77, 38);
    glEnd();

    /* and finally the pins */
    drawCircle(58, 62, 0.5, 20, 0.7, 0.7, 0.7); drawCircle(52, 81, 0.5, 20, 0.7, 0.7, 0.7);
    drawCircle(83, 84, 0.5, 20, 0.7, 0.7, 0.7); drawCircle(82, 65, 0.5, 20, 0.7, 0.7, 0.7);
    drawCircle(97, 39, 0.5, 20, 0.7, 0.7, 0.7); drawCircle(72, 56, 0.5, 20, 0.7, 0.7, 0.7);
    drawCircle(46, 53, 0.5, 20, 0.7, 0.7, 0.7); drawCircle(60, 44, 0.5, 20, 0.7, 0.7, 0.7); drawCircle(77, 38, 0.5, 20, 0.7, 0.7, 0.7);
    drawCircle(93, 58, 0.5, 20, 0.7, 0.7, 0.7); drawCircle(41.5, 77.5, 0.5, 20, 0.7, 0.7, 0.7);
}

void drawDesk(void)
{
    glColor3f(0.3f, 0.23f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2d(20, 15);
        glVertex2d(105, 15);
        glVertex2d(105, 20);
        glVertex2d(20, 20);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(20, 15); glVertex2d(105, 15); glVertex2d(105, 20); glVertex2d(20, 20);
    glEnd();

    glColor3f(0.15f, 0.12f, 0.05f);
    glBegin(GL_QUADS);
        glVertex2d(65, -5);
        glVertex2d(65, 10);
        glVertex2d(105, 10);
        glVertex2d(105, -5);
    glEnd();

    glLineWidth(2.0);
    glColor3f(0.3f, 0.23f, 0.1f);
    glBegin(GL_POLYGON);
        glVertex2d(25, 15);
        glVertex2d(25, -5);
        glVertex2d(65, -5);
        glVertex2d(65, 10);
        glVertex2d(105, 10);
        glVertex2d(105, 15);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(25, 15); glVertex2d(25, -5); glVertex2d(65, -5);
        glVertex2d(65, 10); glVertex2d(105, 10); glVertex2d(105, 15);
    glEnd();

    glColor3f(0.18f, 0.13f, 0.05f);
    glBegin(GL_QUADS);
        glVertex2d(30, -5);
        glVertex2d(30, 10);
        glVertex2d(60, 10);
        glVertex2d(60, -5);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(30, -5); glVertex2d(30, 10); glVertex2d(60, 10); glVertex2d(60, -5);
    glEnd();

    drawCircle(45, 1, 2, 20, 0.95, 0.87, 0.09);
    hollowCircle(45, 1, 2, 20, 0.0, 0.0, 0.0);
}

void drawDeskItems(void)
{
    /* mug */
    glColor3f(0.94, 0.87, 0.61);
    glBegin(GL_POLYGON);
        glVertex2d(80, 20);
        glVertex2d(85, 20);
        glVertex2d(85, 25);
        glVertex2d(80, 25);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2d(78, 21);
        glVertex2d(80, 21);
        glVertex2d(80, 24);
        glVertex2d(78, 24);
    glEnd();

    glColor3f(0.72f, 0.56f, 0.28f);
    glBegin(GL_POLYGON);
        glVertex2d(79, 22);
        glVertex2d(80, 22);
        glVertex2d(80, 23);
        glVertex2d(79, 23);
    glEnd();

    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_LINE_LOOP);
        glVertex2d(80, 20); glVertex2d(80, 21); glVertex2d(78, 21); glVertex2d(78, 24);
        glVertex2d(80, 24); glVertex2d(80, 25); glVertex2d(85, 25); glVertex2d(85, 20);
    glEnd();

    glBegin(GL_LINE_LOOP);
        glVertex2d(79, 22); glVertex2d(80, 22); glVertex2d(80, 23); glVertex2d(79, 23);
    glEnd();
    drawCircle(83, 27.5, 2, 20, 0.7, 0.7, 0.7);
    drawCircle(81, 29, 1.8, 20, 0.7, 0.7, 0.7);
    drawCircle(82.5, 31, 1.6, 20, 0.7, 0.7, 0.7);
    drawCircle(81, 33, 1.4, 20, 0.7, 0.7, 0.7);

    /* books */
    glColor3f(0.36, 0.38, 0.24);
    glBegin(GL_QUADS);
        glVertex2d(40, 20);
        glVertex2d(55, 20);
        glVertex2d(55, 24);
        glVertex2d(40, 24);
    glEnd();

    glColor3f(0.54, 0.23, 0.12);
    glBegin(GL_QUADS);
        glVertex2d(41, 24);
        glVertex2d(54, 24);
        glVertex2d(54, 27.5);
        glVertex2d(41, 27.5);
    glEnd();

    glColor3f(0.97, 0.9, 0.22);
    glBegin(GL_QUADS);
        glVertex2d(42, 20);
        glVertex2d(45, 20);
        glVertex2d(45, 24);
        glVertex2d(42, 24);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2d(43, 24);
        glVertex2d(46, 24);
        glVertex2d(46, 27.5);
        glVertex2d(43, 27.5);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(40, 20); glVertex2d(55, 20); glVertex2d(55, 24); glVertex2d(40, 24);
    glEnd();

    glBegin(GL_LINE_LOOP);
        glVertex2d(41, 24); glVertex2d(54, 24); glVertex2d(54, 27.5); glVertex2d(41, 27.5);
    glEnd();
}

void drawMainMenu(void)
{
    glDisable(GL_DEPTH_TEST);   /* menu is 2D overlay so we need to disable depth */

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 100, 0, 100);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glLineWidth(2.0f);

    /* circles for the wall lighting */
    drawCircle(72, 25, 87, 40, 0.18f, 0.13f, 0.05f);
    drawCircle(72, 25, 77, 40, 0.3f, 0.23f, 0.1f);
    drawCircle(72, 25, 65, 40, 0.53f, 0.41f, 0.2f);
    drawCircle(72, 25, 50, 40, 0.72f, 0.56f, 0.28f);

    /* the board with everything on it */
    glColor3f(0.85f, 0.66f, 0.34f);
    glBegin(GL_QUADS);
        glVertex2d(35, 30);
        glVertex2d(100, 30);
        glVertex2d(100, 90);
        glVertex2d(35, 90);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(35, 30);
        glVertex2d(100, 30);
        glVertex2d(100, 90);
        glVertex2d(35, 90);
    glEnd();

    glColor3f(0.3f, 0.23f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2d(37, 32);
        glVertex2d(105, 32);
        glVertex2d(105, 88);
        glVertex2d(37, 88);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2d(37, 32);
        glVertex2d(105, 32);
        glVertex2d(105, 88);
        glVertex2d(37, 88);
    glEnd();

    drawStickyNotes(); //I put them in a separate function because this was getting too long
    drawDesk();
    drawDeskItems();

    /* semi-transparent circles for a light over the board and desk */
    transparentCircle(72, 25, 87, 40, 0.18f, 0.13f, 0.05f);
    transparentCircle(72, 25, 77, 40, 0.3f, 0.23f, 0.1f);
    transparentCircle(72, 25, 65, 40, 0.53f, 0.41f, 0.2f);
    transparentCircle(72, 25, 50, 40, 0.72f, 0.56f, 0.28f);

    /* hover highlights drawn first, text will paint over them */
    glColor3f(0.85f, 0.66f, 0.34f);
    glBegin(GL_QUADS);
            glVertex2f(10, 45);
            glVertex2f(28, 45);
            glVertex2f(28, 54);
            glVertex2f(10, 54);
    glEnd();

    glBegin(GL_QUADS);
            glVertex2f(10, 34);
            glVertex2f(28, 34);
            glVertex2f(28, 42);
            glVertex2f(10, 42);
    glEnd();


    if (hover1) {
        glColor3f(0.35f, 0.27f, 0.12f);
        glBegin(GL_QUADS);
            glVertex2f(11, 46);
            glVertex2f(27, 46);
            glVertex2f(27, 53);
            glVertex2f(11, 53);
        glEnd();
    }

    if (hover2) {
        glColor3f(0.35f, 0.27f, 0.12f);
        glBegin(GL_QUADS);
            glVertex2f(11, 35);
            glVertex2f(27, 35);
            glVertex2f(27, 41);
            glVertex2f(11, 41);
        glEnd();
    }

    glColor3f(0.98, 0.86, 0.65);
    glBegin(GL_QUADS);
        glVertex2d(10, 68);
        glVertex2d(27, 68);
        glVertex2d(27, 73);
        glVertex2d(10, 73);
    glEnd();

    glColor3f(0.98, 0.86, 0.65);
    glBegin(GL_QUADS);
        glVertex2d(10, 60);
        glVertex2d(30, 60);
        glVertex2d(30, 65);
        glVertex2d(10, 65);
    glEnd();

    /* text drawn after highlights, so it's on top */
    printSome("Unsolved Case", 12, 70, 0.0f, 0.0f, 0.0f);
    printSome("Press Start to begin", 12, 62, 0.0f, 0.0f, 0.0f);
    printSome("Start Game", 14, 49, 1.0f, 1.0f, 1.0f);
    printSome("Quit", 17, 37, 1.0f, 1.0f, 1.0f);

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

    glutSwapBuffers();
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
