#include <GL/glut.h>
#include "wall_decor.h"

// Puts one point on the surface of a wall.
//   along = distance along the wall from its start (x1,z1)
//   y = height
//   side  = -1 or +1 -> which face of the wall (front or back)
// It sits 0.01 in front of the surface so it does not flicker with the wall.
static void wallVertex(const Wall &w, float along, float y, int side)
{
    float offset = WALL_THICKNESS / 2 + 0.01f;
    if (w.z1 == w.z2)
        glVertex3f(w.x1 + along, y, w.z1 + side * offset);   // wall runs along X
    else
        glVertex3f(w.x1 + side * offset, y, w.z1 + along);   // wall runs along Z
}

void drawBricks(const Wall walls[], int numWalls)
{
    // walls - brick lines on the lower part
    //
    //   ___|_____|_____|_____|__    each row is shifted by half a brick
    //   ______|_____|_____|_____    compared to the row below it
    //   ___|_____|_____|_____|__
    //
    glDisable(GL_LIGHTING);
    glColor3f(0.25f, 0.14f, 0.07f);   // dark brown
    glLineWidth(2.0f);
    float brickH = 0.25f;             // brick height  -> 4 rows in the 1 m band
    float brickL = 0.5f;              // brick length

    for (int i = 0; i < numWalls; i++) {
        const Wall &w = walls[i];
        float length = (w.x2 - w.x1) + (w.z2 - w.z1);

        for (int side = -1; side <= 1; side += 2) {
            glBegin(GL_LINES);        // kol 2 vertices there will be one line

            // 1) horizontal lines between the rows (stop at the door opening)
            for (float y = brickH; y < 1.0f; y += brickH) {
                if (!w.hasDoor) {
                    wallVertex(w, 0, y, side); wallVertex(w, length, y, side);
                } else {
                    wallVertex(w, 0, y, side); wallVertex(w, w.doorFrom, y, side);
                    wallVertex(w, w.doorTo, y, side); wallVertex(w, length, y, side);
                }
            }

            // 2) short vertical lines between bricks, one row at a time
            int row = 0;
            for (float y = 0.0f; y < 1.0f; y += brickH) {
                float firstJoint = (row % 2 == 0) ? brickL : brickL / 2;   // the half-brick shift
                for (float d = firstJoint; d < length; d += brickL) {
                    if (w.hasDoor && d >= w.doorFrom && d <= w.doorTo)
                        continue;     // no bricks inside the door opening
                    wallVertex(w, d, y, side);
                    wallVertex(w, d, y + brickH, side);
                }
                row++;
            }

            glEnd();
        }
    }
    glEnable(GL_LIGHTING);
}

void drawDiamonds(const Wall walls[], int numWalls)
{
    // walls - gold diamonds (rhombus shapes) on both sides of every wall
    //
    //              top
    //             /   \   .
    //        left       right      one diamond = 4 corners
    //             \   /
    //            bottom
    //
    glColor3f(0.69f, 0.55f, 0.27f);   // gold
    float spacing = 1.0f;             // one diamond every 1 meter
    float halfW   = 0.2f;             // half the diamond's width
    float halfH   = 0.3f;             // half the diamond's height
    float centerY = 2.0f;             // height of the diamond's center
    float offset  = WALL_THICKNESS / 2 + 0.01f;  // just in front of the wall surface

    for (int i = 0; i < numWalls; i++) {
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
                    glVertex3f(x, centerY - halfH, z);   // bottom
                    glVertex3f(x, centerY, z + halfW);   // right
                    glVertex3f(x, centerY + halfH, z);   // top
                }
                glEnd();
            }
        }
    }
}
