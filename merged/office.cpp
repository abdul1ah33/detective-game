#include <GL/glut.h>
#include <cmath>
#include "office.h"
#include "shapes.h"

// change this to see the safe open (true) or closed (false)
bool safeOpen = false;
bool lampOn = false;

/* =====================================================================
 *  ONE SHEET OF PAPER lying flat, centre (0, 0), at height y.
 *  It is A4 size (21 x 29.7 cm) with 6 grey lines of "text" on it.
 *  'shade' makes some sheets a bit darker, so a stack shows its layers.
 * =================================================================== */
static void sheet(float y, float shade)
{
    glColor3f(0.95f * shade, 0.94f * shade, 0.88f * shade);    // paper
    drawBox(-0.105f, y, -0.148f,  0.105f, y + 0.003f, 0.148f);

    glColor3f(0.45f, 0.45f, 0.48f);                             // text lines
    for (int i = 0; i < 6; i++) {
        float lz = -0.11f + i * 0.04f;
        drawBox(-0.08f, y + 0.003f, lz,  0.07f, y + 0.004f, lz + 0.006f);
    }
}

/* ---------------------------------------------------------------------
 *  SAFE (on the floor, open or closed: see safeOpen at the top)
 *
 *   top view:                          front view (door closed):
 *
 *        back (against the wall)       +---------------------+
 *      +-------------------+           |  +---------------+  |
 *      |  papers   folder  |           |  |  _     o  ::: |  |  <- silver plate:
 *      |                   |           |  | (|)       ::: |  |     handle, key hole,
 *      +-------------------+           |  |           ::: |  |     keypad
 * hinge \                              |  +---------------+  |
 *        \  <- door when open          +---------------------+
 *         \    ('open' degrees)
 *
 *  The body is 5 boxes (bottom, top, left, right, back), so it is
 *  hollow and you can see the documents inside.
 *  The door turns around its hinge (the front-left corner) with glRotatef.
 * ------------------------------------------------------------------- */
void drawSafe(float x, float z, float turn)
{
    float hw = 0.30f, hd = 0.25f;   // half width, half depth: 0.6 wide, 0.5 deep
    float h  = 0.55f;               // 0.55 tall
    float t  = 0.04f;               // thickness of the steel walls
    float dt = 0.04f;               // thickness of the door
    float open  = 0.0f;             // how far the door is open (degrees, 0 = closed)
    if (safeOpen)
        open = 100.0f;
    float shelf = 0.28f;            // height of the shelf inside

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    // ---- the body: black steel ----
    glColor3f(0.06f, 0.06f, 0.07f);
    drawBox(-hw, 0,     -hd,  hw,     t,  hd);     // bottom
    drawBox(-hw, h - t, -hd,  hw,     h,  hd);     // top
    drawBox(-hw, 0,     -hd, -hw + t, h,  hd);     // left
    drawBox( hw - t, 0, -hd,  hw,     h,  hd);     // right
    drawBox(-hw, 0,     -hd,  hw,     h, -hd + t); // back

    // ---- inside: grey lining on the back and the floor, and the shelf ----
    glColor3f(0.28f, 0.28f, 0.30f);
    drawBox(-hw + t, t, -hd + t,  hw - t, h - t, -hd + t + 0.003f);    // back lining
    drawBox(-hw + t, t, -hd + t,  hw - t, t + 0.003f, hd);             // floor lining
    drawBox(-hw + t, shelf, -hd + t,  hw - t, shelf + 0.015f, hd - 0.02f);  // shelf

    // ---- documents on the bottom: a stack of 5 sheets ----
    float shift[5] = { 0.0f, 0.012f, -0.008f, 0.015f, -0.004f };  // not perfectly lined up
    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef(-0.10f + shift[i], 0, 0.02f);
        sheet(t + 0.003f + i * 0.004f, (i % 2 == 0) ? 1.0f : 0.92f);
        glPopMatrix();
    }

    // a small dark-blue notebook next to the stack
    glColor3f(0.10f, 0.14f, 0.30f);
    drawBox(0.08f, t + 0.003f, -0.10f,  0.22f, t + 0.028f, 0.08f);

    // ---- documents on the shelf: a folder tied with a red band ----
    float sy = shelf + 0.015f;                                         // top of the shelf
    glColor3f(0.85f, 0.70f, 0.40f);                                    // the folder
    drawBox(-0.22f, sy, -0.17f,  0.08f, sy + 0.03f, 0.14f);
    glColor3f(0.70f, 0.10f, 0.10f);                                    // the red band
    drawBox(-0.09f, sy, -0.172f,  -0.06f, sy + 0.033f, 0.142f);

    // ---- the door ----
    glPushMatrix();
    glTranslatef(-hw, 0, hd);          // go to the hinge: the front-left corner
    glRotatef(-open, 0, 1, 0);         // swing the door open around it

    //   from here the closed door would go from x = 0 to x = 2*hw,
    //   and its outside face is at z = dt
    float w = 2 * hw;

    glColor3f(0.06f, 0.06f, 0.07f);                                    // black door
    drawBox(0, 0, 0,  w, h, dt);
    glColor3f(0.11f, 0.11f, 0.12f);                                    // raised panel on it
    drawBox(0.04f, 0.04f, dt,  w - 0.04f, h - 0.04f, dt + 0.004f);

    glColor3f(0.78f, 0.78f, 0.80f);                                    // silver plate
    drawBox(0.10f, 0.15f, dt + 0.004f,  0.52f, 0.40f, dt + 0.008f);

    // the round handle: a flat cylinder turned to face out (+Z),
    // with a bar across it like in the picture
    glPushMatrix();
    glTranslatef(0.20f, 0.275f, dt + 0.008f);
    glRotatef(90, 1, 0, 0);            // the cylinder stands on Y, this lays it on Z
    glColor3f(0.60f, 0.60f, 0.63f);
    drawCylinder(0, 0, 0,  0.065f, 0.065f, 0.012f);
    glPopMatrix();
    glColor3f(0.88f, 0.88f, 0.90f);
    drawBox(0.188f, 0.215f, dt + 0.02f,  0.212f, 0.335f, dt + 0.04f);  // the bar

    glColor3f(0.40f, 0.40f, 0.42f);                                    // key hole
    drawBox(0.29f, 0.32f, dt + 0.008f,  0.31f, 0.34f, dt + 0.011f);

    // the keypad: dark panel, 3 lights on top, 3 x 4 buttons
    glColor3f(0.12f, 0.12f, 0.13f);
    drawBox(0.36f, 0.17f, dt + 0.008f,  0.49f, 0.38f, dt + 0.011f);

    if (safeOpen)
        glColor3f(0.10f, 0.95f, 0.20f);                                // green light: on when open
    else
        glColor3f(0.08f, 0.30f, 0.10f);                                // green light: off
    drawBox(0.375f, 0.355f, dt + 0.011f,  0.39f, 0.367f, dt + 0.014f);
    glColor3f(0.35f, 0.08f, 0.08f);                                    // the other two: off
    drawBox(0.41f,  0.355f, dt + 0.011f,  0.425f, 0.367f, dt + 0.014f);
    drawBox(0.445f, 0.355f, dt + 0.011f,  0.46f,  0.367f, dt + 0.014f);

    glColor3f(0.70f, 0.70f, 0.72f);                                    // buttons
    for (int row = 0; row < 4; row++)
        for (int col = 0; col < 3; col++) {
            float bx = 0.372f + col * 0.04f;
            float by = 0.185f + row * 0.04f;
            drawBox(bx, by, dt + 0.011f,  bx + 0.028f, by + 0.028f, dt + 0.016f);
        }

    glPopMatrix();   // end of the door

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  FILING CABINET (back against a wall, drawers in the front)
 *
 *   front view:   +-----------+
 *                 | [label]   |
 *                 |   ====    |   <- one drawer: front panel, label, handle
 *                 |-----------|
 *                 |   ...     |   x 4 drawers, drawn with a loop
 *                 +-----------+
 *
 *  Each drawer front is a bit smaller than its space, so the grey body
 *  shows as a thin line between the drawers.
 * ------------------------------------------------------------------- */
void drawFilingCabinet(float x, float z, float turn)
{
    float hw = 0.23f, hd = 0.30f;   // half width, half depth: 0.46 x 0.6
    float h  = 1.32f;               // 1.32 tall
    int   drawers = 4;
    float base = 0.06f;             // the bottom strip under the drawers
    float dh = (h - base) / drawers;   // height of one drawer

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    glColor3f(0.42f, 0.44f, 0.47f);                     // grey metal body
    drawBox(-hw, 0, -hd,  hw, h, hd);

    for (int i = 0; i < drawers; i++) {
        float y0 = base + i * dh;                       // bottom of this drawer
        float y1 = y0 + dh;                             // top of this drawer

        glColor3f(0.55f, 0.57f, 0.60f);                 // drawer front, sticks out 1.5 cm
        drawBox(-hw + 0.02f, y0 + 0.01f, hd,  hw - 0.02f, y1 - 0.01f, hd + 0.015f);

        glColor3f(0.92f, 0.90f, 0.80f);                 // the paper label
        drawBox(-0.05f, y1 - 0.07f, hd + 0.015f,  0.05f, y1 - 0.04f, hd + 0.018f);

        glColor3f(0.15f, 0.15f, 0.16f);                 // the handle, under the label
        drawBox(-0.08f, y1 - 0.12f, hd + 0.015f,  0.08f, y1 - 0.10f, hd + 0.04f);
    }

    glPopMatrix();
}

/* =====================================================================
 *  THE 8 = two circles, one on top of the other
 *
 *        _
 *       / \    <- top circle
 *       \_/
 *       / \    <- bottom circle
 *       \_/
 *
 *  r = radius of one circle. The 8 is 4r tall, (cx, cy) = its middle,
 *  so the bottom circle's centre is r under it and the top one r over it.
 * =================================================================== */

// a circle line on the wall (for the shadow), 'width' pixels thick
static void flatRing(float cx, float cy, float r, float width, float z)
{
    glLineWidth(width);
    glBegin(GL_LINE_LOOP);               // connects the points, and the last one back to the first
    for (int i = 0; i < 32; i++) {       // 32 points around the circle
        float a = i * 2 * 3.14159265f / 32;
        glVertex3f(cx + r * cosf(a), cy + r * sinf(a), z);
    }
    glEnd();
    glLineWidth(1.0f);                   // back to normal for everything else
}

// the 8 flat on the wall
static void flatEight(float cx, float cy, float r, float width, float z)
{
    flatRing(cx, cy - r, r, width, z);   // bottom circle
    flatRing(cx, cy + r, r, width, z);   // top circle
}

// a ring of small balls standing up (for the sculpture), like the bracelet
static void beadRing(float cx, float cy, float z, float r, float bead)
{
    for (int i = 0; i < 12; i++) {
        float a = i * 2 * 3.14159265f / 12;
        drawSphere(cx + r * cosf(a), cy + r * sinf(a), z, bead);
    }
}

/* ---------------------------------------------------------------------
 *  THE LIGHT + SHADOW on the wall
 *
 *  No real shadows here: when the lamp is on we just paint a soft yellow
 *  circle on the wall (see-through, with blending) and a dark digit inside it.
 *  Lighting is off for this, so the colours show exactly as they are.
 * ------------------------------------------------------------------- */
static void drawLampLight(float cx, float cy, float r, float wallZ)
{
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   // use the alpha = see-through

    // the light: bright in the middle, fading out at the edge
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(1.0f, 0.85f, 0.50f, 0.70f);
    glVertex3f(cx, cy, wallZ + 0.003f);              // middle
    glColor4f(1.0f, 0.85f, 0.50f, 0.0f);
    for (int i = 0; i <= 32; i++) {
        float a = i * 2 * 3.14159265f / 32;
        glVertex3f(cx + 0.60f * cosf(a), cy + 0.48f * sinf(a), wallZ + 0.003f);   // a wide oval
    }
    glEnd();

    // the shadow: a dark 8
    glColor4f(0.05f, 0.04f, 0.03f, 0.75f);
    flatEight(cx, cy, r, 8.0f, wallZ + 0.006f);   // lines 8 pixels thick

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

/* ---------------------------------------------------------------------
 *  DESK LAMP (side view, the wall is on the left)
 *
 *            ___
 *   wall   <(o__|      <- green shade, bulb inside
 *    |          |      <- brass stem
 *    |  ||:      |
 *    |  ||:    ===     <- base
 *    |  sculpture
 * ------------------------------------------------------------------- */
void drawDeskLamp(float x, float z)
{
    float y = 0.76f;    // desk top (same as DESK_HEIGHT)

    // base, stem, and an arm going toward the wall
    glColor3f(0.75f, 0.60f, 0.20f);
    drawCylinder(x, y, z,  0.09f, 0.08f, 0.02f);
    drawBox(x - 0.012f, y + 0.02f, z - 0.012f,  x + 0.012f, y + 0.36f, z + 0.012f);
    drawBox(x - 0.012f, y + 0.34f, z - 0.16f,   x + 0.012f, y + 0.36f, z + 0.012f);

    // the shade: a cone lying down, its wide end toward the wall
    glPushMatrix();
    glTranslatef(x, y + 0.33f, z - 0.16f);
    glRotatef(-70, 1, 0, 0);           // the cone grows up (+Y), this points it at the wall and a bit up
    glColor3f(0.08f, 0.35f, 0.18f);
    drawCylinder(0, 0, 0,  0.03f, 0.08f, 0.12f);

    // the bulb, at the open end: glowing when on
    if (lampOn) {
        glDisable(GL_LIGHTING);
        glColor3f(1.0f, 0.95f, 0.70f);
        drawSphere(0, 0.13f, 0, 0.045f);
        glEnable(GL_LIGHTING);
    } else {
        glColor3f(0.75f, 0.75f, 0.70f);
        drawSphere(0, 0.13f, 0, 0.045f);
    }
    glPopMatrix();

    // the sculpture: two small rings of bronze balls on a post, one on top
    // of the other, between the lamp and the wall
    float sz   = z - 0.55f;        // its depth
    float r    = 0.03f;            // radius of one ring
    float midY = y + 0.44f;        // where the two rings touch (high, in the light)
    glColor3f(0.25f, 0.15f, 0.08f);
    drawBox(x - 0.06f, y, sz - 0.06f,  x + 0.06f, y + 0.03f, sz + 0.06f);   // stand
    glColor3f(0.40f, 0.27f, 0.12f);
    drawBox(x - 0.005f, y + 0.03f, sz - 0.005f,  x + 0.005f, midY - 2 * r, sz + 0.005f);   // stem
    glColor3f(0.55f, 0.38f, 0.18f);
    beadRing(x, midY - r, sz, r, 0.008f);   // bottom ring
    beadRing(x, midY + r, sz, r, 0.008f);   // top ring

    // the shadow on the top wall (z = 0.1): an 8 at height 1.47, circles 0.15 big
    float wallZ   = 0.1f;
    float shadowY = 1.47f;
    float shadowR = 0.15f;

    if (lampOn)
        drawLampLight(x, shadowY, shadowR, wallZ);
}
