#ifndef HOUSE_H
#define HOUSE_H

/*
 * house.h - the building: rooms (floors) and walls (with doorways).
 *
 *
 *   x: 0   3          10              21          28
 * z=0  +---+---[door]--+----------------+-----------+   <- front door
 *      | B [ ] Entrance [ ]   Office     |  Storage  |   <- doors: entrance -> balcony,
 *      | a |           |                |           |            entrance -> office
 * 4.5  | l +-[ ]-------+-----------[ ]--+-------[ ]-+   <- corridor doors are
 *      | c |        C O R R I D O R                 |      never facing
 * 6.5  | o +-----------------[ ]--------+--[ ]------+      each other
 *      | n |                            |           |
 *      | y[ ]       Dining Room        [ ] Kitchen  |   <- doors: dining -> balcony,
 *      |   |                            |           |            dining -> kitchen
 * 12   +---+----------------------------+-----------+
 *      |              Back Garden (green floor)      |
 * 18   +---------------------------------------------+
 *
 *   X goes left to right on paper, Z goes top to bottom on paper.
 *   The balcony has no walls on its outside edges, only a low railing.
 *
 *   Y is "up" (height above the floor).
 *   1 unit is about 1 metre. A person will be about 1.8 units tall or 1.7 idk msh hatfr2
 */

const float HOUSE_WIDTH    = 28.0f;  // along X (balcony included)
const float HOUSE_DEPTH    = 12.0f;  // along Z (without the back garden)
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

// collision: true if a circle at (x, z) with this radius touches a wall
// (door openings are free) or the balcony railing. Reads walls[] automatically.
bool hitsWall(float x, float z, float radius);

#endif
