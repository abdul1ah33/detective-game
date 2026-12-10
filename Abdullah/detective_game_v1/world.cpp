#include <GL/glut.h>
#include <cmath>
#include "world.h"
#include "house.h"
#include "furniture.h"
#include "crime_scene.h"

/* ======================================================================
 *  THE OBJECTS TABLE  - the only place where objects get their positions
 *
 *  Rooms (to know which numbers to use):
 *    Entrance  x  3 -> 10,  z 0   -> 4.5      Storage  x 21 -> 28,  z 0 -> 4.5
 *    Office    x 10 -> 21,  z 0   -> 4.5      Kitchen  x 21 -> 28,  z 6.5 -> 12
 *    Corridor  x  3 -> 28,  z 4.5 -> 6.5      Dining   x  3 -> 21,  z 6.5 -> 12
 *
 *  The inside face of a wall is 0.1 away from the wall line
 *  (e.g. the top wall is at z = 0, so its inside face is at z = 0.1).
 * ====================================================================== */
static const WorldObject objects[] = {
    //  type           x       z       name              text (when the player examines it)

    // --- office ---
    { DESK,          15.5f,  1.2f,   0,                0 },
    { COMPUTER,      15.5f,  1.2f,   "Computer",       "The computer is still on." },
    { CHAIR,         15.5f,  2.05f,  0,                0 },
    { BOOKSHELF,     18.2f,  0.29f,  "Bookshelf",      "Rows of old books." },

    // --- crime scene (office) ---
    { CHALK_OUTLINE, 12.3f,  2.4f,   "Chalk outline",  "This is where the body was found." },
    { BROKEN_WINDOW, 12.0f,  0.1f,   "Broken window",  "The glass is on the inside of the room." },

    // --- plants ---
    { PLANT,          4.3f,  0.55f,  0,                0 },   // entrance: left of the front door
    { PLANT,          7.7f,  0.55f,  0,                0 },   // entrance: right of the front door
    { PLANT,         20.45f, 0.55f,  0,                0 },   // office: top-right corner
    { PLANT,          3.55f, 11.45f, 0,                0 },   // dining room: bottom-left corner
};
static const int NUM_OBJECTS = sizeof(objects) / sizeof(objects[0]);


/* ----------------------------------------------------------------------
 *  SIZE of each type on the floor, for collision:
 *  half the width (along X) and half the depth (along Z).
 *  0, 0 = you can walk over it (like the chalk outline).
 *  The order must match the ObjectType enum in world.h.
 * -------------------------------------------------------------------- */
static const float typeSize[][2] = {
    //  halfW   halfD
    {  0.80f,  0.40f },   // DESK          (1.6 x 0.8)
    {  0.23f,  0.23f },   // CHAIR         (0.45 x 0.45)
    {  0.00f,  0.00f },   // COMPUTER      (it is on the desk, the desk blocks)
    {  1.00f,  0.18f },   // BOOKSHELF     (2.0 x 0.36)
    {  0.27f,  0.27f },   // PLANT         (the pot)
    {  0.00f,  0.00f },   // CHALK_OUTLINE (on the floor, walk over it)
    {  0.00f,  0.00f },   // BROKEN_WINDOW (it is on the wall, the wall blocks)
};


// draws ONE object: picks the right drawing function for its type
static void drawObject(const WorldObject &o)
{
    switch (o.type) {
        case DESK:          drawDesk(o.x, o.z);         break;
        case CHAIR:         drawChair(o.x, o.z);        break;
        case COMPUTER:      drawComputer(o.x, o.z);     break;
        case BOOKSHELF:     drawBookshelf(o.x, o.z);    break;
        case PLANT:         drawPlant(o.x, o.z);        break;
        case CHALK_OUTLINE: drawChalkOutline(o.x, o.z); break;
        case BROKEN_WINDOW: drawBrokenWindow(o.x, o.z); break;
    }
}

void drawWorld()
{
    for (int i = 0; i < NUM_OBJECTS; i++)
        drawObject(objects[i]);
}


/* ----------------------------------------------------------------------
 *  COLLISION
 *
 *  A character is a circle on the floor: centre (x, z), size 'radius'.
 *  Every solid object is a rectangle. We grow the rectangle by the radius
 *  on every side, then just check if (x, z) is inside it:
 *
 *        +-----------------+
 *        |   +---------+   |    inner box = the desk
 *        |   |  desk   |   |    outer box = desk + radius
 *        |   +---------+   |    centre of the player inside the outer box
 *        +-----------------+    -> the player touches the desk
 * -------------------------------------------------------------------- */
bool isBlocked(float x, float z, float radius)
{
    // 1) walls: read automatically from the walls[] table in house.cpp
    if (hitsWall(x, z, radius))
        return true;

    // 2) objects from the table above
    for (int i = 0; i < NUM_OBJECTS; i++) {
        const WorldObject &o = objects[i];
        float halfW = typeSize[o.type][0];
        float halfD = typeSize[o.type][1];
        if (halfW == 0 && halfD == 0)
            continue;                            // walkable, skip it

        if (x > o.x - halfW - radius && x < o.x + halfW + radius &&
            z > o.z - halfD - radius && z < o.z + halfD + radius)
            return true;
    }
    return false;
}


/* ----------------------------------------------------------------------
 *  INTERACTION
 *  Finds the closest object that has a name and is within
 *  INTERACT_DISTANCE of (x, z). Returns 0 if there is none.
 * -------------------------------------------------------------------- */
const WorldObject *findNearby(float x, float z)
{
    const WorldObject *best = 0;
    float bestDist = INTERACT_DISTANCE;

    for (int i = 0; i < NUM_OBJECTS; i++) {
        const WorldObject &o = objects[i];
        if (o.name == 0)
            continue;                            // can't be examined

        float dx = x - o.x;
        float dz = z - o.z;
        float dist = sqrtf(dx * dx + dz * dz);   // distance on the floor (Pythagoras)

        if (dist < bestDist) {
            bestDist = dist;
            best = &o;
        }
    }
    return best;
}

