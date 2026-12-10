#ifndef SHAPES_H
#define SHAPES_H

/*
 * header files are used in c so that I can import the function of a certain cpp file to another cpp file
 * shapes.h - small reusable drawing helpers
 *
 * Everything in the game (walls, floors, furniture,
 *                         and maybe characters later on?)
 * can be built out of these basic shapes.
 * for now we only have drawBox
 */

// Draws a solid box between corner (x1, y1, z1) and corner (x2, y2, z2).
// The box is "axis-aligned": its sides are parallel to the X, Y and Z axes.
// Each face gets a normal so OpenGL lighting can shade it correctly.
void drawBox(float x1, float y1, float z1,
             float x2, float y2, float z2);

// Draws a solid ball with its centre at (x, y, z).
void drawSphere(float x, float y, float z, float radius);

// Draws a standing cylinder: its bottom circle is centred at (x, y, z)
// and it goes UP by 'height'. The top is closed with a flat disk.
// If bottomR and topR are different, it gets wider or narrower going up
// (like a flower pot).
void drawCylinder(float x, float y, float z,
                  float bottomR, float topR, float height);

#endif
