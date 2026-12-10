#include <GL/glut.h>
#include "shapes.h"

/*
 * A box has 6 faces. Each face is a quad (4 corners).
 * Before each face we call glNormal3f() with the direction the face is
 * pointing - lighting uses this to decide how bright the face should be.
 */


// Draws a solid box between corner (x1, y1, z1) and corner (x2, y2, z2).
// they must be opposite to each other (diagonally opposite corners of the box)
// The box is "axis-aligned": its sides are parallel to the X, Y and Z axes.
// Each face gets a normal so OpenGL lighting can shade it correctly.
void drawBox(float x1, float y1, float z1,
             float x2, float y2, float z2)
{
    glBegin(GL_QUADS);

    // top face (pointing up, +Y)
    glNormal3f(0, 1, 0);
    glVertex3f(x1, y2, z1); glVertex3f(x1, y2, z2);
    glVertex3f(x2, y2, z2); glVertex3f(x2, y2, z1);

    // bottom face (pointing down, -Y)
    glNormal3f(0, -1, 0);
    glVertex3f(x1, y1, z1); glVertex3f(x2, y1, z1);
    glVertex3f(x2, y1, z2); glVertex3f(x1, y1, z2);

    // front face (+Z)
    glNormal3f(0, 0, 1);
    glVertex3f(x1, y1, z2); glVertex3f(x2, y1, z2);
    glVertex3f(x2, y2, z2); glVertex3f(x1, y2, z2);

    // back face (-Z)
    glNormal3f(0, 0, -1);
    glVertex3f(x1, y1, z1); glVertex3f(x1, y2, z1);
    glVertex3f(x2, y2, z1); glVertex3f(x2, y1, z1);

    // right face (+X)
    glNormal3f(1, 0, 0);
    glVertex3f(x2, y1, z1); glVertex3f(x2, y2, z1);
    glVertex3f(x2, y2, z2); glVertex3f(x2, y1, z2);

    // left face (-X)
    glNormal3f(-1, 0, 0);
    glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z2);
    glVertex3f(x1, y2, z2); glVertex3f(x1, y2, z1);

    glEnd();
}



/*
 * Round shapes: OpenGL's helper libraries already know how to build them
 * out of many small flat pieces, so we don't do the maths ourselves.
 *
 *   glutSolidSphere  (GLUT) - a ball
 *   gluCylinder      (GLU)  - a tube, it can be wider at one end
 *   gluDisk          (GLU)  - a flat circle, used to close the top of the tube
 *
 * These functions always draw around the point (0, 0, 0), so we first
 * MOVE that point with glTranslatef. glPushMatrix / glPopMatrix save and
 * restore the position, so the move doesn't affect anything drawn later.
 */

// a "quadric" is an object GLU needs for its round shapes;
static GLUquadric *quad = 0;

static GLUquadric *getQuad()
{
    if (quad == 0)
        quad = gluNewQuadric();   // created the first time we need it
    return quad;
}

void drawSphere(float x, float y, float z, float radius)
{
    glPushMatrix();
    glTranslatef(x, y, z);              // move to the center of the ball
    glutSolidSphere(radius, 16, 12);    // 16 slices around, 12 stacks top to bottom
    glPopMatrix();
}

void drawCylinder(float x, float y, float z,
                  float bottomR, float topR, float height)
{
    glPushMatrix();
    glTranslatef(x, y, z);              // move to the centre of the bottom circle
    glRotatef(-90, 1, 0, 0);            // gluCylinder grows along Z: turn it to grow UP (+Y)
    gluCylinder(getQuad(), bottomR, topR, height, 16, 1);
    glTranslatef(0, 0, height);         // go to the top of the tube
    gluDisk(getQuad(), 0, topR, 16, 1); // close it with a flat circle
    glPopMatrix();
}
