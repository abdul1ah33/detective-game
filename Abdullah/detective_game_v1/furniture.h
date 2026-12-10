#ifndef FURNITURE_H
#define FURNITURE_H

/*
 * furniture.h - furniture pieces, built from drawBox()
 *               (and drawCylinder / drawSphere for the plants).
 *
 * Each function takes a position (x, z) on the floor = the CENTRE of the
 * piece, so to move a piece you only change those two numbers.
 *
 * All pieces "face" -Z (toward the top of the plan / the north wall):
 *   - the desk's front edge (where you sit) is on its +Z side
 *   - the chair's backrest is on its +Z side, so you sit facing -Z
 *   - the monitor's screen points toward +Z (toward the chair)
 */

const float DESK_HEIGHT = 0.76f;   // height of the desk top surface (metres)

// a desk: a flat top on 4 legs
void drawDesk(float x, float z);

// a simple chair: a seat on 4 legs with a backrest
void drawChair(float x, float z);

// a computer: monitor + stand + keyboard on the desk, PC tower under it.
// (x, z) = the centre of the desk it stands on.
void drawComputer(float x, float z);

// a bookshelf full of books, standing with its back against a wall
// that is on its -Z side (so the books face +Z, into the room)
void drawBookshelf(float x, float z);

// a potted plant: a pot (cylinder) with a green bush (sphere) on top
void drawPlant(float x, float z);

// (where each piece stands is decided in the objects[] table in world.cpp)

#endif
