#include <GL/glut.h>
#include "crime_scene.h"
#include <cmath>
#include "shapes.h"
#include "furniture.h"   // for COUNTER_HEIGHT (the knife lies on the counter)

/* ---------------------------------------------------------------------
 *  CHALK OUTLINE
 *
 *  The outline is just a list of points on the floor, going once around
 *  the body. Each point is { x, z } measured from the CENTRE of the body,
 *  in metres. The head points toward -Z (the top of the plan).
 *
 *
 *                 +-----+   +--+
 *                 | head|   |  |   <- right arm: out to the side,
 *     +-----------+     +---+  |      then the forearm goes up
 *     +-----------+     +------+
 *        ^        |     |
 *    left arm     |     |
 *  straight out   |     |
 *                 |  +  |
 *                 |  |  |
 *         +-------+  |  |          <- left leg: thigh goes down, then
 *         |          |  |             the lower leg turns to the left
 *         +----------+  |             (= the bent knee)
 *                    |  |
 *                    +--+          <- right leg: straight
 *
 *  To change the shape, move the numbers. Draw it on paper first: x goes
 *  right, z goes DOWN (toward the feet).
 * ------------------------------------------------------------------- */
static const float outline[][2] = {
    //   x       z
    // head (a square)
    { -0.17f, -0.80f },   // top left of the head
    {  0.17f, -0.80f },   // top right of the head
    {  0.17f, -0.46f },   // bottom right of the head = top of the right arm

    // right arm: out to the side, then the forearm goes up
    {  0.43f, -0.46f },   // inner corner of the elbow
    {  0.43f, -0.80f },   // inner side of the forearm, at the hand
    {  0.55f, -0.80f },   // outer side of the hand
    {  0.55f, -0.34f },   // outer corner of the elbow
    {  0.20f, -0.34f },   // armpit

    // right side of the body, continuing down the straight right leg
    {  0.20f,  0.76f },   // bottom of the right leg (outer)
    {  0.03f,  0.76f },   // bottom of the right leg (inner)
    {  0.03f,  0.16f },   // between the legs

    // left leg: thigh goes straight down, then the lower leg turns
    // out to the left (bent knee)
    { -0.03f,  0.16f },
    { -0.03f,  0.56f },   // bottom of the lower leg (right end)
    { -0.50f,  0.56f },   // bottom of the foot (left end)
    { -0.50f,  0.38f },   // top of the foot (left end)
    { -0.20f,  0.38f },   // knee: the thigh turns into the lower leg here

    // left side of the body, then the left arm straight out to the side
    { -0.20f, -0.34f },   // armpit
    { -0.62f, -0.34f },   // bottom of the hand
    { -0.62f, -0.46f },   // top of the hand
    { -0.17f, -0.46f },   // bottom left of the head (then the loop closes)
};
static const int NUM_OUTLINE_POINTS = sizeof(outline) / sizeof(outline[0]);

void drawChalkOutline(float x, float z)
{
    glDisable(GL_LIGHTING);           // chalk: always the same bright white, no shading
    glColor3f(0.95f, 0.95f, 0.95f);
    glLineWidth(3.0f);

    // GL_LINE_LOOP: connects point to the next one,
    // AND connects the last point back to the first -> a closed shape
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < NUM_OUTLINE_POINTS; i++)
        glVertex3f(x + outline[i][0],    // move the point to where the body lies
                   0.01f,                // just above the floor so it does not flicker
                   z + outline[i][1]);
    glEnd();

    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
}

/* ---------------------------------------------------------------------
 *  BROKEN WINDOW
 *
 *  It is NOT a real hole in the wall: it is drawn flat on the inside face
 *  of the office's TOP wall (the outside wall at z = 0), like the diamonds.
 *
 *  The inside face of that wall is at z = 0.1 (wall at z = 0, half the
 *  thickness = 0.1). So every point of the window has z a tiny bit MORE
 *  than 0.1 (= in front of the wall, inside the room), and we only choose
 *  x and y:
 *
 *      y (up)
 *      2.4  +---------------------+
 *           |##/            \#####|     # = glass still in the frame
 *           |#/              \####|         (pale blue triangles)
 *           |                  \##|
 *           |      dark night     |     the middle is dark blue:
 *           |\                    |     the glass is gone there
 *           |#\     /\        /###|
 *      1.2  +---------------------+
 *         11.3                  12.7  -> x (along the wall)
 * ------------------------------------------------------------------- */

// size of the window (its position comes from the objects[] table in world.cpp)
static const float WIN_HALF_W = 0.7f;    // half the width -> the window is 1.4 m wide
static const float WIN_Y1 = 1.2f;        // bottom edge (height above the floor)
static const float WIN_Y2 = 2.4f;        // top edge

// Glass pieces still stuck in the frame. Every 3 points = 1 triangle.
// Each point is { x, y } measured from the BOTTOM-LEFT corner of the
// window, so { 0, 0 } is that corner and { 1.4, 1.2 } is the top-right one.
static const float frameGlass[][2] = {
    // top-left corner
    { 0.00f, 1.20f },  { 0.45f, 1.20f },  { 0.15f, 0.95f },
    { 0.00f, 1.20f },  { 0.15f, 0.95f },  { 0.00f, 0.60f },
    // top-right corner
    { 1.40f, 1.20f },  { 1.00f, 1.20f },  { 1.25f, 0.90f },
    { 1.40f, 1.20f },  { 1.25f, 0.90f },  { 1.40f, 0.55f },
    // bottom-left corner
    { 0.00f, 0.00f },  { 0.50f, 0.00f },  { 0.10f, 0.30f },
    { 0.00f, 0.00f },  { 0.10f, 0.30f },  { 0.00f, 0.45f },
    // bottom-right corner
    { 1.40f, 0.00f },  { 1.00f, 0.00f },  { 1.30f, 0.30f },
    // one long sharp piece sticking up from the bottom
    { 0.60f, 0.00f },  { 0.85f, 0.00f },  { 0.75f, 0.40f },
};
static const int NUM_FRAME_GLASS = sizeof(frameGlass) / sizeof(frameGlass[0]);

// Glass pieces on the floor, inside the room under the window.
// (Glass falls INTO the room -> the window was broken from OUTSIDE: a clue!)
// Every 3 points = 1 triangle. Each point is { x, z } measured from the
// window's left edge on the floor (WIN_X1, WIN_Z).
// z is positive = going away from the wall, into the room.
static const float floorGlass[][2] = {
    { 0.30f, 0.20f },  { 0.42f, 0.12f },  { 0.40f, 0.28f },
    { 0.65f, 0.45f },  { 0.70f, 0.33f },  { 0.80f, 0.40f },
    { 0.90f, 0.15f },  { 0.95f, 0.05f },  { 1.05f, 0.12f },
    { 0.35f, 0.60f },  { 0.38f, 0.52f },  { 0.48f, 0.58f },
    { 1.10f, 0.30f },  { 1.15f, 0.18f },  { 1.22f, 0.26f },
    { 0.85f, 0.70f },  { 0.92f, 0.62f },  { 0.96f, 0.72f },
};
static const int NUM_FLOOR_GLASS = sizeof(floorGlass) / sizeof(floorGlass[0]);

void drawBrokenWindow(float x, float z)
{
    // the window's edges, worked out from its middle (x) and the wall face (z)
    float WIN_Z  = z;                  // inside face of the wall
    float WIN_X1 = x - WIN_HALF_W;     // left edge  (seen from inside the room)
    float WIN_X2 = x + WIN_HALF_W;     // right edge

    // 1) the wooden frame: 4 boxes around the window.
    //    They stick out 'depth' from the wall (toward +Z, into the room), so
    //    they make a deep "box" around the glass -> the glass looks set back
    //    INTO the wall. (We can't move the glass into the wall itself: the
    //    wall is a solid box and would cover it.)
    glColor3f(0.30f, 0.18f, 0.09f);   // dark wood
    float t     = 0.06f;              // frame thickness
    float depth = 0.18f;              // how far the frame sticks out of the wall
    drawBox(WIN_X1 - t, WIN_Y2,        WIN_Z,  WIN_X2 + t, WIN_Y2 + t, WIN_Z + depth);          // top
    drawBox(WIN_X1 - t, WIN_Y1 - 0.1f, WIN_Z,  WIN_X2 + t, WIN_Y1,     WIN_Z + depth + 0.06f);  // sill (bottom), a bit more
    drawBox(WIN_X1 - t, WIN_Y1,        WIN_Z,  WIN_X1,     WIN_Y2,     WIN_Z + depth);          // left side
    drawBox(WIN_X2,     WIN_Y1,        WIN_Z,  WIN_X2 + t, WIN_Y2,     WIN_Z + depth);          // right side

    // the next parts are flat colours, no shading (like the chalk)
    glDisable(GL_LIGHTING);

    // 2) the dark night "behind" the window: one rectangle, 2 cm in front of the wall
    glColor3f(0.05f, 0.07f, 0.15f);   // dark night blue
    glBegin(GL_QUADS);
        glVertex3f(WIN_X1, WIN_Y1, WIN_Z + 0.02f);
        glVertex3f(WIN_X2, WIN_Y1, WIN_Z + 0.02f);
        glVertex3f(WIN_X2, WIN_Y2, WIN_Z + 0.02f);
        glVertex3f(WIN_X1, WIN_Y2, WIN_Z + 0.02f);
    glEnd();

    // 3) the glass still in the frame: 3 cm in front of the wall (in front of the night)
    // GL_TRIANGLES: like GL_QUADS, but every 3 vertices make one triangle
    glColor3f(0.70f, 0.85f, 0.95f);   // pale blue glass
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < NUM_FRAME_GLASS; i++)
        glVertex3f(WIN_X1 + frameGlass[i][0],    // along the wall from the left edge
                   WIN_Y1 + frameGlass[i][1],    // up from the bottom edge
                   WIN_Z + 0.03f);
    glEnd();

    // 4) the glass pieces on the floor, just above it so they do not flicker
    /*
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < NUM_FLOOR_GLASS; i++)
        glVertex3f(WIN_X1 + floorGlass[i][0],
                   0.01f,
                   WIN_Z + floorGlass[i][1]);
    glEnd();
    */

    glEnable(GL_LIGHTING);
}

/* ---------------------------------------------------------------------
 *  BRACELET (on the floor)
 *
 *   top view:     o o o
 *               o       o      12 small gold balls (beads)
 *               o   +   o      in a circle around the centre
 *               o       o
 *                 o o o
 *
 *  Each bead goes around the circle with cos / sin:
 *    angle of bead i = i * (360 / 12) degrees
 *    x = centre + r * cos(angle),   z = centre + r * sin(angle)
 * ------------------------------------------------------------------- */
void drawBracelet(float x, float z)
{
    int   beads = 12;
    float r     = 0.06f;    // radius of the ring (12 cm across)
    float bead  = 0.014f;   // radius of one bead

    glColor3f(0.90f, 0.72f, 0.20f);   // gold
    for (int i = 0; i < beads; i++) {
        float a = i * (2 * 3.14159f / beads);           // angle in radians
        drawSphere(x + r * cosf(a), bead, z + r * sinf(a), bead);   // y = bead: it sits on the floor
    }
}

/* ---------------------------------------------------------------------
 *  KNIFE (lying on the kitchen counter, pointing +X before the turn)
 *
 *   top view:   [==handle==]|==blade=====>      * = blood drops
 *                        *        *    *
 *                             *
 *
 *  Every blood drop is a very flat red cylinder (a circle 1 mm tall).
 * ------------------------------------------------------------------- */

// the blood drops: { x, z, radius }, measured from the middle of the knife
static const float blood[][3] = {
    //   x        z       r
    {  0.10f,   0.000f,  0.010f },   // on the blade
    {  0.18f,  -0.004f,  0.007f },   // on the blade
    {  0.14f,   0.070f,  0.025f },   // on the counter, next to the blade
    {  0.25f,  -0.060f,  0.014f },   // on the counter, near the tip
    { -0.04f,   0.080f,  0.011f },   // on the counter, near the handle
    {  0.04f,  -0.075f,  0.008f },   // on the counter
};
static const int NUM_BLOOD = sizeof(blood) / sizeof(blood[0]);

void drawKnife(float x, float z, float turn)
{
    float y = COUNTER_HEIGHT;          // everything lies on top of the counter

    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(turn, 0, 1, 0);

    glColor3f(0.08f, 0.08f, 0.08f);                                    // black handle
    drawBox(-0.14f, 0.0f, -0.016f,  0.0f, 0.024f, 0.016f);

    glColor3f(0.50f, 0.50f, 0.52f);                                    // metal piece between them
    drawBox(0.0f, 0.0f, -0.020f,  0.012f, 0.026f, 0.020f);

    glColor3f(0.80f, 0.80f, 0.83f);                                    // the blade (thin)
    drawBox(0.012f, 0.004f, -0.022f,  0.20f, 0.010f, 0.014f);
    drawBox(0.20f,  0.004f, -0.012f,  0.24f, 0.010f, 0.008f);          // narrower near the tip

    // the blood drops. The ones on the blade start on top of the blade,
    // the others on the counter (1 mm above it, so they don't flicker)
    glColor3f(0.50f, 0.02f, 0.02f);                                    // dark red
    for (int i = 0; i < NUM_BLOOD; i++) {
        float bx = blood[i][0], bz = blood[i][1], br = blood[i][2];
        bool onBlade = (bx > 0.012f && bx < 0.24f && bz > -0.022f && bz < 0.014f);
        float by = onBlade ? 0.010f : 0.001f;
        drawCylinder(bx, by, bz,  br, br, 0.001f);
    }

    glPopMatrix();
}
