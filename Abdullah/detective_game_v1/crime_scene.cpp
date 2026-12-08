#include <GL/glut.h>
#include "crime_scene.h"
#include "shapes.h"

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

// where the window is on the wall
static const float WIN_Z  = 0.1f;    // inside face of the top wall
static const float WIN_X1 = 11.3f;   // left edge  (seen from inside the room)
static const float WIN_X2 = 12.7f;   // right edge
static const float WIN_Y1 = 1.2f;    // bottom edge (height above the floor)
static const float WIN_Y2 = 2.4f;    // top edge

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

void drawBrokenWindow()
{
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
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < NUM_FLOOR_GLASS; i++)
        glVertex3f(WIN_X1 + floorGlass[i][0],
                   0.01f,
                   WIN_Z + floorGlass[i][1]);
    glEnd();

    glEnable(GL_LIGHTING);
}

/* ---------------------------------------------------------------------
 *  CRIME SCENE  (office goes from x 10 -> 21 and z 0 -> 4.5)
 *  The body lay under the broken window, on the left side of the office.
 * ------------------------------------------------------------------- */
void drawCrimeScene()
{
    drawChalkOutline(12.3f, 2.4f);
    drawBrokenWindow();
}
