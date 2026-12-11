#include <GL/glut.h>
#include "floor_decor.h"

/* ---------------------------------------------------------------------
 *  WOOD FLOOR (seen from above)
 *
 *   x1                                                   x2
 *   +--------+------------+------------+------------+-----+  z1
 *   |  row 0 |            |            |            |     |
 *   +------------+------------+------------+------------+-+
 *   |  row 1     |            |            |            | |   every row is
 *   +----+------------+------------+------------+---------+   shifted a bit,
 *   |row2|            |            |            |         |   so the joints
 *   +----+------------+------------+------------+---------+   don't line up
 *                                                            z2
 *
 *  It is drawn in 2 steps, like the bricks on the walls:
 *    1) every plank is a flat rectangle, in one of 3 wood colours
 *    2) dark lines between the planks
 * ------------------------------------------------------------------- */

// 3 slightly different wood colours, so the planks don't all look the same
static const float woodShades[3][3] = {
    { 0.36f, 0.22f, 0.12f },   // a bit darker
    { 0.40f, 0.25f, 0.13f },   // normal
    { 0.44f, 0.27f, 0.14f },   // a bit lighter
};

void drawWoodFloor(float x1, float z1, float x2, float z2)
{
    float plankW = 0.5f;   // plank width  (across, along Z)
    float plankL = 1.0f;   // plank length (along X)

    // 1) the planks: one row at a time, from the top (z1) down to z2
    glNormal3f(0, 1, 0);   // all planks face up (for the lighting)
    int row = 0;
    for (float z = z1; z < z2; z += plankW) {
        float zEnd = z + plankW;
        if (zEnd > z2) zEnd = z2;           // the last row may be cut short

        // shift every row by 0, 1/3 or 2/3 of a plank
        float shift = (row % 3) * plankL / 3;

        int col = 0;
        for (float x = x1 - shift; x < x2; x += plankL) {
            // cut the plank at the room's edges
            float a = x;
            float b = x + plankL;
            if (a < x1) a = x1;
            if (b > x2) b = x2;

            // pick one of the 3 colours (a simple pattern that looks random)
            const float *c = woodShades[(row + col * 2) % 3];
            glColor3f(c[0], c[1], c[2]);

            // the plank: a flat rectangle just above the floor box (y = 0)
            glBegin(GL_QUADS);
                glVertex3f(a, 0.002f, z);
                glVertex3f(a, 0.002f, zEnd);
                glVertex3f(b, 0.002f, zEnd);
                glVertex3f(b, 0.002f, z);
            glEnd();

            col++;
        }
        row++;
    }

    // 2) dark lines between the planks (a bit higher, so they are on top)
    glDisable(GL_LIGHTING);
    glColor3f(0.20f, 0.12f, 0.07f);   // dark wood, for the lines between planks
    glLineWidth(2.0f);
    glBegin(GL_LINES);                // every 2 vertices = one line

    row = 0;
    for (float z = z1; z < z2; z += plankW) {
        float zEnd = z + plankW;
        if (zEnd > z2) zEnd = z2;

        // the long line along the top of this row (skip the room's edge)
        if (z > z1) {
            glVertex3f(x1, 0.004f, z);
            glVertex3f(x2, 0.004f, z);
        }

        // the short lines where two planks meet in this row
        float shift = (row % 3) * plankL / 3;
        for (float x = x1 - shift + plankL; x < x2; x += plankL) {
            if (x <= x1) continue;    // that joint is outside the room
            glVertex3f(x, 0.004f, z);
            glVertex3f(x, 0.004f, zEnd);
        }
        row++;
    }

    glEnd();
    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
}


/* ---------------------------------------------------------------------
 *  TILE FLOOR (seen from above) - like a chess board
 *
 *   x1                         x2
 *   +----+----+----+----+----+   z1
 *   |####|    |####|    |####|        #### = dark red tile
 *   +----+----+----+----+----+             = cream tile
 *   |    |####|    |####|    |
 *   +----+----+----+----+----+
 *   |####|    |####|    |####|
 *   +----+----+----+----+----+   z2
 *
 *  Tile (row, col) is dark when row + col is even, cream when it is odd,
 *  so the colours always alternate in both directions.
 * ------------------------------------------------------------------- */
void drawTileFloor(float x1, float z1, float x2, float z2)
{
    float tile = 0.5f;   // every tile is 50 cm x 50 cm

    glNormal3f(0, 1, 0);   // all tiles face up (for the lighting)
    glBegin(GL_QUADS);

    int row = 0;
    for (float z = z1; z < z2; z += tile) {
        float zEnd = z + tile;
        if (zEnd > z2) zEnd = z2;           // the last row may be cut short

        int col = 0;
        for (float x = x1; x < x2; x += tile) {
            float xEnd = x + tile;
            if (xEnd > x2) xEnd = x2;       // the last column may be cut short

            if ((row + col) % 2 == 0)
                glColor3f(0.45f, 0.10f, 0.10f);   // dark red
            else
                glColor3f(0.90f, 0.85f, 0.72f);   // cream

            // a flat square just above the floor box (y = 0)
            glVertex3f(x,    0.002f, z);
            glVertex3f(x,    0.002f, zEnd);
            glVertex3f(xEnd, 0.002f, zEnd);
            glVertex3f(xEnd, 0.002f, z);

            col++;
        }
        row++;
    }

    glEnd();
}
