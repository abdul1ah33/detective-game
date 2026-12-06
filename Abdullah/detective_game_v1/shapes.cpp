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

