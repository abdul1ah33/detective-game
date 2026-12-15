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

// a big manager desk (2.4 x 1.1): thick top, 2 drawer blocks, PC tower under it.
// turn 0 = you sit on its +Z side, 180 = you sit on its -Z side
void drawDesk(float x, float z, float turn);

// a simple chair: a seat on 4 legs with a backrest
void drawChair(float x, float z);

// a computer: monitor + stand + keyboard, standing on a desk at (x, z).
// turn 0 = screen looks +Z (the tower is part of the desk now)
void drawComputer(float x, float z, float turn);

// a bookshelf full of books, standing with its back against a wall
// that is on its -Z side (so the books face +Z, into the room)
void drawBookshelf(float x, float z);

// a potted plant: a pot (cylinder) with a green bush (sphere) on top
void drawPlant(float x, float z);

/* ---------------- KITCHEN ----------------
 * These three take an extra 'turn' (in degrees, around the Y axis).
 *   turn =   0 -> back against a wall on the -Z side, front looks +Z
 *   turn = -90 -> back against a wall on the +X side, front looks -X
 *   turn =  90 -> back against a wall on the -X side, front looks +X
 *   turn = 180 -> back against a wall on the +Z side, front looks -Z
 */
const float COUNTER_HEIGHT = 0.90f;   // height of the kitchen worktop
const float CUPBOARD_WIDTH = 0.80f;   // every cupboard / the oven is 0.8 wide
const float CUPBOARD_DEPTH = 0.60f;   //                          and 0.6 deep

// a tall white fridge: freezer door on top, big door below
void drawFridge(float x, float z, float turn);

// a floor cupboard: two doors with handles, a worktop on top
void drawCupboard(float x, float z, float turn);

// an oven, same size as a cupboard: cooktop with 4 burners on top,
// black front with 4 yellow knobs and a grey glass window
void drawOven(float x, float z, float turn);

/* ---------------- DINING ROOM ---------------- */
const float DINING_TABLE_HEIGHT = 1.0f;   // height of the dining table top (the bag sits on it)

// a big dining table (3.2 x 1.4, 1.0 tall) on 4 legs, with a cloth runner along the middle.
// (the chairs around it are normal chairs, turned with the 'turn' column)
void drawDiningTable(float x, float z);

// a rug on the floor (6.0 x 3.6): dark red border, gold line, red middle
void drawRug(float x, float z);

// a dark leather bag with a round top and a gold handle, standing on the
// dining table. turn = which way it is turned (0 = long side along X)
void drawBag(float x, float z, float turn);

/* ---------------- BALCONY ---------------- */

// a soft sofa: base, back, 2 arms, a seat cushion and pillows.
// halfW = half its width (0.9 = sofa, 0.45 = armchair).
// turn like the kitchen: 0 = back on the -Z side, front looks +Z
void drawSofa(float x, float z, float turn, float halfW);

// a low wooden coffee table (0.6 x 1.0, long side along Z) with a mug and a book
void drawCoffeeTable(float x, float z);

/* ---------------- BACK GARDEN ---------------- */

// flower bushes along the left, right and bottom edges of the back garden
// (x 0..28, z 12..18), one every 1 m
void drawGardenBushes();

// (where each piece stands is decided in the objects[] table in world.cpp)

#endif
