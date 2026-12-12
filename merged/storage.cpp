#include <GL/glut.h>
#include "storage.h"
#include "shapes.h"

/* =====================================================================
 *  CARTON - one closed cardboard box (used by the pyramid and the pile)
 *
 *  Its corners on the floor are (x1, z1) -> (x2, z2), it starts at
 *  height y and is h tall. 'shade' makes some boxes a bit darker,
 *  so a pile doesn't look like one big block.
 *
 *  tape = 0 : yellow tape over the top from front to back,
 *             and down the front and the back a little
 *  tape = 1 : light tape over the top from left to right,
 *             and down the left and the right side a little
 *
 *        tape 0                 tape 1
 *      +---||---+             +--------+
 *      |   ||   |             |========|
 *      |   ||   |             +--------+
 *      |        |             |        |
 *      +--------+             +--------+
 * =================================================================== */
static void carton(float x1, float z1, float x2, float z2,
                   float y, float h, float shade, int tape)
{
    float top = y + h;
    float cx  = (x1 + x2) / 2;     // middle of the box
    float cz  = (z1 + z2) / 2;
    float t   = 0.03f;             // half the width of the tape
    float down = h * 0.35f;        // how far the tape goes down the sides

    // the box itself: cardboard brown
    glColor3f(0.80f * shade, 0.58f * shade, 0.36f * shade);
    drawBox(x1, y, z1,  x2, top, z2);

    if (tape == 0) {
        glColor3f(0.80f, 0.62f, 0.20f);                                // yellow tape
        drawBox(cx - t, top, z1 - 0.004f,  cx + t, top + 0.004f, z2 + 0.004f);  // over the top
        drawBox(cx - t, top - down, z2,  cx + t, top, z2 + 0.004f);            // down the front
        drawBox(cx - t, top - down, z1 - 0.004f,  cx + t, top, z1);            // down the back
    } else {
        glColor3f(0.93f, 0.86f, 0.76f);                                // light tape
        drawBox(x1 - 0.004f, top, cz - t,  x2 + 0.004f, top + 0.004f, cz + t);  // over the top
        drawBox(x2, top - down, cz - t,  x2 + 0.004f, top, cz + t);            // down the right
        drawBox(x1 - 0.004f, top - down, cz - t,  x1, top, cz + t);            // down the left
    }
}

/* ---------------------------------------------------------------------
 *  BOX PYRAMID (three boxes)
 *
 *   front view:      +------+
 *                    |  ||  |
 *                    +--++--+
 *                |------||------|
 *                |      ||      |
 *                +------++------+
 * ------------------------------------------------------------------- */
void drawBoxPyramid(float x, float z, float turn)
{
    float s = 0.5f;    // every box is 0.5 x 0.45 x 0.5

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    carton(-s,     -s / 2,  0.0f, s / 2,  0.0f,  0.45f, 1.00f, 0);   // bottom left
    carton( 0.0f,  -s / 2,  s,    s / 2,  0.0f,  0.45f, 0.93f, 0);   // bottom right
    carton(-s / 2, -s / 2,  s / 2, s / 2, 0.45f, 0.45f, 0.97f, 0);   // on top, in the middle

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  BOX PILE (five boxes of different sizes)
 *
 *   front view:         +-------+
 *                  +----+--+    |
 *                  |  big  +----+    <- small box on top of the big one
 *          +-------+       |  |-----|
 *          | long  |  +----+--+     |
 *          |       |  | small |     |
 *          +-------+--+-------+-----+
 * ------------------------------------------------------------------- */
void drawBoxPile(float x, float z, float turn)
{
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    //      x1      z1      x2      z2      y      h     shade  tape
    carton(-0.20f, -0.35f,  0.40f,  0.15f,  0.0f,  0.70f, 1.00f, 1);  // big one at the back
    carton(-0.05f, -0.30f,  0.40f,  0.05f,  0.70f, 0.25f, 0.92f, 1);  // small one on top of it
    carton(-0.75f, -0.10f, -0.20f,  0.30f,  0.0f,  0.35f, 0.95f, 1);  // long one on the left
    carton( 0.42f, -0.20f,  0.72f,  0.20f,  0.0f,  0.40f, 1.03f, 1);  // narrow one on the right
    carton(-0.10f,  0.17f,  0.35f,  0.45f,  0.0f,  0.20f, 0.97f, 1);  // flat one in front

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  OPEN BOX
 *
 *   front view:   \            /      <- the four flaps lean OUT
 *                  \__________/
 *                  |          |       <- four thin walls + a bottom,
 *                  |          |          so you can see inside
 *                  +----------+
 *
 *  Each flap is a thin board standing up on the top edge of a wall.
 *  glRotatef turns it outward by 'lean' degrees around that edge.
 * ------------------------------------------------------------------- */
void drawOpenBox(float x, float z, float turn)
{
    float hw = 0.25f, hd = 0.20f;   // 0.5 wide, 0.4 deep
    float h  = 0.30f;               // 0.3 tall
    float th = 0.01f;               // cardboard thickness
    float flap = 0.18f;             // flap length
    float lean = 40.0f;             // how far the flaps lean out (degrees)

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    // outside walls: cardboard brown
    glColor3f(0.76f, 0.60f, 0.42f);
    drawBox(-hw, 0, hd - th,  hw, h, hd);          // front
    drawBox(-hw, 0, -hd,      hw, h, -hd + th);    // back
    drawBox(-hw, 0, -hd,     -hw + th, h, hd);     // left
    drawBox( hw - th, 0, -hd, hw, h, hd);          // right

    // the bottom inside: darker, it is in the shadow
    glColor3f(0.50f, 0.38f, 0.25f);
    drawBox(-hw + th, 0, -hd + th,  hw - th, 0.01f, hd - th);

    // the four flaps
    glColor3f(0.72f, 0.56f, 0.38f);

    glPushMatrix();                         // front flap: leans toward +Z
    glTranslatef(0, h, hd);
    glRotatef(lean, 1, 0, 0);
    drawBox(-hw, 0, -th,  hw, flap, 0);
    glPopMatrix();

    glPushMatrix();                         // back flap: leans toward -Z
    glTranslatef(0, h, -hd);
    glRotatef(-lean, 1, 0, 0);
    drawBox(-hw, 0, 0,  hw, flap, th);
    glPopMatrix();

    glPushMatrix();                         // right flap: leans toward +X
    glTranslatef(hw, h, 0);
    glRotatef(-lean, 0, 0, 1);
    drawBox(-th, 0, -hd,  0, flap, hd);
    glPopMatrix();

    glPushMatrix();                         // left flap: leans toward -X
    glTranslatef(-hw, h, 0);
    glRotatef(lean, 0, 0, 1);
    drawBox(0, 0, -hd,  th, flap, hd);
    glPopMatrix();

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  BREAKER (on the wall)
 *
 *   front view:   +---------+_
 *                 |         | |
 *                 |   /\    | |  <- yellow lever on the right side
 *                 |  /z \   |-'
 *                 | /____\  |    <- yellow triangle with a black bolt
 *                 |         |
 *                 +---------+
 *                    |   |       <- two black cables
 * ------------------------------------------------------------------- */
void drawBreaker(float x, float z, float turn)
{
    float y1 = 1.10f, y2 = 1.65f;   // bottom and top of the box
    float f  = 0.15f;               // the front face (the box is 15 cm deep)
    float size = 2.0f;              // how much bigger than the numbers below (1 = normal)
    float midY = (y1 + y2) / 2;     // grow around the middle of the box,
                                    // so it gets bigger but stays at the same height

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);
    glTranslatef(0, midY, 0);       // move to the middle of the box,
    glScalef(size, size, size);     // make everything bigger from there,
    glTranslatef(0, -midY, 0);      // and move back

    // the grey box
    glColor3f(0.35f, 0.36f, 0.38f);
    drawBox(-0.20f, y1, 0.0f,  0.20f, y2, f);

    // the yellow warning triangle, 3 mm in front of the box
    glNormal3f(0, 0, 1);
    glColor3f(0.95f, 0.78f, 0.10f);
    glBegin(GL_TRIANGLES);
        glVertex3f(-0.10f, 1.30f, f + 0.003f);
        glVertex3f( 0.10f, 1.30f, f + 0.003f);
        glVertex3f( 0.00f, 1.48f, f + 0.003f);
    glEnd();

    // the black lightning bolt on it: two thin triangles, 5 mm in front
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_TRIANGLES);
        glVertex3f( 0.020f, 1.45f, f + 0.005f);    // upper half
        glVertex3f(-0.030f, 1.37f, f + 0.005f);
        glVertex3f( 0.005f, 1.37f, f + 0.005f);

        glVertex3f(-0.005f, 1.38f, f + 0.005f);    // lower half
        glVertex3f( 0.030f, 1.38f, f + 0.005f);
        glVertex3f(-0.020f, 1.32f, f + 0.005f);
    glEnd();

    // the lever on the right side: dark pivot + yellow handle pointing up
    glColor3f(0.20f, 0.20f, 0.22f);
    drawBox(0.20f, 1.38f, 0.04f,  0.24f, 1.46f, 0.10f);
    glColor3f(0.85f, 0.75f, 0.15f);
    drawBox(0.21f, 1.46f, 0.05f,  0.24f, 1.64f, 0.09f);

    // two black cables coming out of the bottom
    glColor3f(0.05f, 0.05f, 0.05f);
    drawBox(-0.08f, 0.95f, 0.05f,  -0.06f, y1, 0.07f);
    drawBox( 0.05f, 0.95f, 0.05f,   0.07f, y1, 0.07f);

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  SCREWDRIVER (lying on the floor, pointing +X before the turn)
 *
 *   top view:   [==wood==]=------------=
 *                handle  ring   shaft   flat tip
 * ------------------------------------------------------------------- */
void drawScrewdriver(float x, float z, float turn)
{
    float size = 1.5f;              // how much bigger than the numbers below (1 = normal)
                                    // (1.6 is the biggest that still fits inside the open box)

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);
    glScalef(size, size, size);     // it grows from the floor, so it stays on the floor

    glColor3f(0.60f, 0.40f, 0.20f);                                   // wooden handle
    drawBox(-0.13f, 0.0f, -0.018f,  0.0f, 0.036f, 0.018f);

    glColor3f(0.55f, 0.55f, 0.58f);                                   // metal ring
    drawBox(0.0f, 0.008f, -0.012f,  0.015f, 0.028f, 0.012f);

    glColor3f(0.15f, 0.15f, 0.17f);                                   // black shaft
    drawBox(0.015f, 0.013f, -0.005f,  0.16f, 0.023f, 0.005f);
    drawBox(0.16f, 0.015f, -0.009f,  0.18f, 0.021f, 0.009f);           // flat tip

    glPopMatrix();
}
