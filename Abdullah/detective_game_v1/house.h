#ifndef HOUSE_H
#define HOUSE_H

/*
 * house.h - the building: rooms (floors) and walls (with doorways).
 *
 *
 *   (0,0) ------------------------------------> X  (left to right on paper)
 *     |  ENTRANCE |         OFFICE        body |
 *     |           |----------door--------------|
 *     |   door    |                            |
 *     |  police   |   wife  butler  cw1  cw2   |
 *     |           |        player              |
 *     +-------------------------------------- (24,11)
 *     v
 *     Z  (top to bottom on paper)
 *
 *   Y is "up" (height above the floor).
 *   1 unit is about 1 metre. A person will be about 1.8 units tall or 1.7 idk msh hatfr2
 */

const float HOUSE_WIDTH    = 24.0f;  // along X
const float HOUSE_DEPTH    = 11.0f;  // along Z
const float WALL_HEIGHT    = 3.0f;
const float WALL_THICKNESS = 0.2f;
const float DOOR_HEIGHT    = 2.2f;

// A room is just a rectangle on the floor with a name and a floor colour.
struct Room {
    const char *name;
    float x1, z1, x2, z2;    // corners of the rectangle
    float r, g, b;           // floor colour
};

// A wall is a straight line from (x1,z1) to (x2,z2).
// Walls must be horizontal (z1 == z2) or vertical (x1 == x2) on the plan.
// If hasDoor is true, there is an opening from doorFrom to doorTo,
// measured as a distance along the wall starting from (x1,z1).
struct Wall {
    float x1, z1, x2, z2;
    bool  hasDoor;
    float doorFrom, doorTo;
};

void drawHouse();        // floors + walls
void drawRoomLabels();   // room names floating in 3D (helps compare with the plan)

#endif
