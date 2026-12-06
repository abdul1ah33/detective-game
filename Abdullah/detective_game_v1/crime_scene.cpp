#include <GL/glut.h>
#include "crime_scene.h"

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
 *  CRIME SCENE  (office goes from x 7 -> 24 and z 0 -> 5)
 *  The body lay on the right side of the office, like in the drawing.
 * ------------------------------------------------------------------- */
void drawCrimeScene()
{
    drawChalkOutline(20.5f, 2.6f);
}
