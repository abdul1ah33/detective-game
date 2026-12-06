#include <GL/glut.h>
#include "wall_decor.h"

// Puts one point on the surface of a wall.
//   along = distance along the wall from its start (x1,z1)
//   y = height
//   side  = -1 or +1 -> which face of the wall (front or back)
//   gap   = how far in front of the wall surface (default 0.01) so it does
//           not flicker with the wall. Things drawn on top of other
//           decorations use a slightly bigger gap.
static void wallVertex(const Wall &w, float along, float y, int side, float gap = 0.01f)
{
    float offset = WALL_THICKNESS / 2 + gap;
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
    glColor3f(0.14f, 0.065f, 0.028f); // very dark brown (same as the plank lines in the ai-version)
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

// Tells the lighting which way a face of the wall points.
static void wallNormal(const Wall &w, int side)
{
    if (w.z1 == w.z2) glNormal3f(0, 0, side);   // wall runs along X -> faces point -Z / +Z
    else              glNormal3f(side, 0, 0);   // wall runs along Z -> faces point -X / +X
}

// A flat rectangle on one face of a wall:
// from distance a to b along the wall, from height y1 to y2.
static void wallRect(const Wall &w, float a, float b, float y1, float y2, int side, float gap)
{
    glBegin(GL_QUADS);
    wallNormal(w, side);
    wallVertex(w, a, y1, side, gap);
    wallVertex(w, b, y1, side, gap);
    wallVertex(w, b, y2, side, gap);
    wallVertex(w, a, y2, side, gap);
    glEnd();
}

// A diamond on one face of a wall, centred at distance d along the wall and
// height cy. half = distance from the centre to each corner.
//
//              top
//             /   \   .
//        left       right      one diamond = 4 corners
//             \   /
//            bottom
//
static void wallDiamond(const Wall &w, float d, float cy, float half, int side, float gap)
{
    glBegin(GL_QUADS);
    wallNormal(w, side);
    wallVertex(w, d - half, cy,        side, gap);   // left
    wallVertex(w, d,        cy - half, side, gap);   // bottom
    wallVertex(w, d + half, cy,        side, gap);   // right
    wallVertex(w, d,        cy + half, side, gap);   // top
    glEnd();
}

// The wallpaper design, drawn on the burgundy upper wall:
//
//   ====================================   <- crown strip (dark wood)
//   |    <>    |    <>    |    <>    |      <- gold diamond with a lighter
//   |    <>    |    <>    |    <>    |         burgundy inside, between
//   |    <>    |    <>    |    <>    |         thin gold stripes
//   ====================================   <- between bricks and upper wall (dark wood)
//   bricks ...
//
void drawDiamonds(const Wall walls[], int numWalls)
{
    float tile    = 0.75f;   // the pattern repeats every 0.75 m (sideways and upwards)
    float outer   = 0.21f;   // half size of the gold diamond (the outline)
    float inner   = 0.14f;   // half size of the lighter burgundy diamond inside it
    float stripeW = 0.05f;   // width of the gold stripes
    float firstY  = 1.3f;    // centre height of the lowest row of diamonds
    float railY1  = 0.98f, railY2 = 1.08f;   // chair rail (between bricks and wallpaper)
    float crownY  = 2.9f;                    // crown strip: from here to the top of the wall

    for (int i = 0; i < numWalls; i++) {
        const Wall &w = walls[i];
        float length = (w.x2 - w.x1) + (w.z2 - w.z1);

        // side = -1 and +1 -> draw on both faces of the wall
        for (int side = -1; side <= 1; side += 2) {

            // 1) thin gold stripes, one every 'tile'
            //    (over a door they only start above the door)
            glColor3f(0.59f, 0.45f, 0.22f);   // dark gold
            for (float d = 0.0f; d < length; d += tile) {
                float bottom = 1.0f;
                if (w.hasDoor && d + stripeW > w.doorFrom && d < w.doorTo)
                    bottom = DOOR_HEIGHT;
                wallRect(w, d, d + stripeW, bottom, crownY, side, 0.01f);
            }

            // 2) diamonds, between the stripes, in rows going up
            for (float d = tile / 2; d < length; d += tile) {
                for (float y = firstY; y < crownY; y += tile) {
                    // skip diamonds that would sit inside a door opening
                    bool overDoor = w.hasDoor && d + outer > w.doorFrom && d - outer < w.doorTo;
                    if (overDoor && y - outer < DOOR_HEIGHT)
                        continue;

                    glColor3f(0.69f, 0.55f, 0.27f);   // gold (big diamond = the outline)
                    wallDiamond(w, d, y, outer, side, 0.01f);
                    glColor3f(0.49f, 0.16f, 0.20f);   // lighter burgundy (small diamond on top)
                    wallDiamond(w, d, y, inner, side, 0.015f);
                }
            }

            // 3) dark wood strips: chair rail (stops at the door)
            glColor3f(0.25f, 0.13f, 0.06f);
            if (!w.hasDoor) {
                wallRect(w, 0, length, railY1, railY2, side, 0.03f);
            } else {
                wallRect(w, 0, w.doorFrom, railY1, railY2, side, 0.03f);
                wallRect(w, w.doorTo, length, railY1, railY2, side, 0.03f);
            }
            wallRect(w, 0, length, crownY, WALL_HEIGHT, side, 0.03f);
        }
    }
}
