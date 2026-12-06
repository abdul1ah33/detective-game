#include <GL/glut.h>
#include "house.h"
#include "shapes.h"

/* ---------------------------------------------------------------------
 *  By changing the numbers here, you can reshape the house - nothing else needs
 *  to change.
 * ------------------------------------------------------------------- */

static const Room rooms[] = {
    //  name         x1    z1    x2    z2     floor colour
    { "Entrance",   0.0f, 0.0f,  7.0f, 11.0f,  0.55f, 0.50f, 0.45f },  // grey
    { "Office",     7.0f, 0.0f, 24.0f,  5.0f,  0.45f, 0.30f, 0.18f },  // dark wood
    { "Main Room",  7.0f, 5.0f, 24.0f, 11.0f,  0.60f, 0.42f, 0.25f },  // light wood
};
static const int NUM_ROOMS = sizeof(rooms) / sizeof(rooms[0]);

static const Wall walls[] = {
    //   x1     z1     x2     z2    door?  from   to
    // --- outside walls ---
    {  0.0f,  0.0f, 24.0f,  0.0f,  true,  2.5f, 4.5f },  // top (north): FRONT DOOR of the entrance
    {  0.0f, 11.0f, 24.0f, 11.0f,  false, 0,    0    },  // bottom (south)
    {  0.0f,  0.0f,  0.0f, 11.0f,  false, 0,    0    },  // left (west)
    { 24.0f,  0.0f, 24.0f, 11.0f,  false, 0,    0    },  // right (east)

    // --- inside walls ---
    {  7.0f,  0.0f,  7.0f, 11.0f,  true,  7.0f, 9.0f },  // entrance | main room   (door near the policeman)
    {  7.0f,  5.0f, 24.0f,  5.0f,  true,  3.0f, 5.0f },  // office   / main room   (door at x = 10..12)
};
static const int NUM_WALLS = sizeof(walls) / sizeof(walls[0]);

/* ---------------------------------------------------------------------
 *  WALL DRAWING
 * ------------------------------------------------------------------- */

// Draws one piece of a wall: from distance a to distance b along the wall,
// from height yBottom to yTop.
// mn el a5er blockaya wall kda mn 8er door wla ay 7aga
static void drawWallPiece(const Wall &w, float a, float b, float yBottom, float yTop)
{
    float t = WALL_THICKNESS / 2;

    if (w.z1 == w.z2) {
        // horizontal wall on the plan: it runs along X
        drawBox(w.x1 + a, yBottom, w.z1 - t,
                w.x1 + b, yTop,    w.z1 + t);
    } else {
        // vertical wall on the plan: it runs along Z
        drawBox(w.x1 - t, yBottom, w.z1 + a,
                w.x1 + t, yTop,    w.z1 + b);
    }
}

// hena b2a I am using el fn el fatet to draw 3 different walls w leave a gap for el door
// in case door = true asln
// otherwise hyrsem blockaya wall kamla
// yBottom / yTop = which horizontal band of the wall to draw
// (e.g. 0 -> 1 for the lower wood part, 1 -> WALL_HEIGHT for the upper part)
static void drawWall(const Wall &w, float yBottom, float yTop)
{
    // length of the wall (one of the two differences is zero) ahhhhhhhhhh my brain is melting
    float length = (w.x2 - w.x1) + (w.z2 - w.z1);

    // to get start of the wall and the end
    float start = -WALL_THICKNESS / 2;
    float end   = length + WALL_THICKNESS / 2;

    if (!w.hasDoor) {
        drawWallPiece(w, start, end, yBottom, yTop);
    } else {
        //  [ piece before door ][ door opening ][ piece after door ]
        //                       [   lintel     ]   <- the bit above the door
        drawWallPiece(w, start,    w.doorFrom, yBottom, yTop);
        drawWallPiece(w, w.doorTo, end,        yBottom, yTop);

        // the lintel only exists above DOOR_HEIGHT, so only draw it
        // if this band reaches above the door
        if (yTop > DOOR_HEIGHT) {
            float lintelBottom = (yBottom > DOOR_HEIGHT) ? yBottom : DOOR_HEIGHT;
            drawWallPiece(w, w.doorFrom, w.doorTo, lintelBottom, yTop);
        }
    }
}

/* ---------------------------------------------------------------------
 *  PUBLIC FUNCTIONS
 * ------------------------------------------------------------------- */

void drawHouse()
{
    // floors: a very thin box for each room
    for (int i = 0; i < NUM_ROOMS; i++) {
        const Room &r = rooms[i];
        glColor3f(r.r, r.g, r.b);
        drawBox(r.x1, -0.05f, r.z1, r.x2, 0.0f, r.z2);
    }

    // walls - lower part (floor -> 1 m): wood brown
    glColor3f(0.47f, 0.29f, 0.16f);
    for (int i = 0; i < NUM_WALLS; i++)
        drawWall(walls[i], 0.0f, 1.0f);

    // walls - upper part (1 m -> top): burgundy
    glColor3f(0.37f, 0.11f, 0.15f);
    for (int i = 0; i < NUM_WALLS; i++)
        drawWall(walls[i], 1.0f, WALL_HEIGHT);

    // walls - gold diamonds (rhombus shapes) on both sides of every wall
    //
    //              top
    //             /   \   .
    //       left <     > right      one diamond = 4 corners
    //             \   /
    //            bottom
    //
    glColor3f(0.69f, 0.55f, 0.27f);   // gold
    float spacing = 1.0f;             // one diamond every 1 metre
    float halfW   = 0.2f;             // half the diamond's width
    float halfH   = 0.3f;             // half the diamond's height
    float centerY = 2.0f;             // height of the diamond's centre
    float offset  = WALL_THICKNESS / 2 + 0.01f;  // just in front of the wall surface

    for (int i = 0; i < NUM_WALLS; i++) {
        const Wall &w = walls[i];
        float length = (w.x2 - w.x1) + (w.z2 - w.z1);
        bool horizontal = (w.z1 == w.z2);

        // walk along the wall, one diamond at a time
        for (float d = 0.5f; d < length; d += spacing) {

            // skip diamonds that would sit over a door opening
            if (w.hasDoor && d + halfW > w.doorFrom && d - halfW < w.doorTo)
                continue;

            // side = -1 and +1 -> draw on both faces of the wall
            for (int side = -1; side <= 1; side += 2) {
                glBegin(GL_QUADS);
                if (horizontal) {
                    // wall runs along X, its faces point toward -Z / +Z
                    float x = w.x1 + d;
                    float z = w.z1 + side * offset;
                    glNormal3f(0, 0, side);
                    glVertex3f(x - halfW, centerY, z);   // left
                    glVertex3f(x, centerY - halfH, z);   // bottom
                    glVertex3f(x + halfW, centerY, z);   // right
                    glVertex3f(x, centerY + halfH, z);   // top
                } else {
                    // wall runs along Z, its faces point toward -X / +X
                    float x = w.x1 + side * offset;
                    float z = w.z1 + d;
                    glNormal3f(side, 0, 0);
                    glVertex3f(x, centerY, z - halfW);   // left
                    glVertex3f(x, centerY - halfH, z);           // bottom
                    glVertex3f(x, centerY, z + halfW);   // right
                    glVertex3f(x, centerY + halfH, z);           // top
                }
                glEnd();
            }
        }
    }
}

// el function di chatgpt cuz bgd ana bakrah el strings fl c w zehe2t w
// w msh mohtam bl strings, da eh el shalal da!!
void drawRoomLabels()
{
    glDisable(GL_LIGHTING);
    glColor3f(1, 1, 1);
    for (int i = 0; i < NUM_ROOMS; i++) {
        const Room &r = rooms[i];
        float cx = (r.x1 + r.x2) / 2;
        float cz = (r.z1 + r.z2) / 2;
        glRasterPos3f(cx - 1.0f, 0.1f, cz);
        for (const char *c = r.name; *c; c++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
    glEnable(GL_LIGHTING);
}
