#ifndef WORLD_H
#define WORLD_H

/*
 * world.h - EVERY object in the house, in ONE table (in world.cpp).
 *
 *   To move, add or remove furniture / plants / crime scene things,
 *   only edit the  objects[]  table at the top of world.cpp.
 *   Drawing, collision and interaction all read that same table,
 *   so they always stay in the same place.
 *
 * Coordinates (same as the rest of the game):
 *   1 unit = 1 metre, Y is up, the floor is at y = 0,
 *   X goes left -> right on the plan, Z goes top -> bottom on the plan.
 *
 * For the characters / gameplay code, only these 3 functions are needed:
 *
 *   drawWorld()                -> draws every object (call it every frame)
 *   isBlocked(x, z, radius)    -> true if a character standing at (x, z)
 *                                 would touch a wall or a solid object
 *   findNearby(x, z)           -> the object the player can examine from
 *                                 (x, z), or 0 if there is none close enough
 */

// the kinds of objects we know how to draw
enum ObjectType {
    DESK,
    CHAIR,
    COMPUTER,        // stands on a desk: give it a point on the desk, can be turned
    BOOKSHELF,       // its back must touch a wall on its -Z side
    PLANT,
    CHALK_OUTLINE,
    BROKEN_WINDOW,   // x = middle of the window, z = inside face of the wall
    FRIDGE,          // kitchen pieces: can be turned with the 'turn' column
    CUPBOARD,
    OVEN,
    BOX_PYRAMID,     // storage pieces (see storage.h): can be turned too
    BOX_PILE,
    OPEN_BOX,
    BREAKER,         // on a wall: x, z = the point on the wall's inside face
    SCREWDRIVER,     // lying on the floor: walk over it
    SAFE,            // office piece (see office.h): can be turned too
    BRACELET,        // crime scene: on the floor, walk over it
    KNIFE,           // crime scene: on a kitchen counter, give it the counter's x, z
    DINING_TABLE,
    RUG,             // on the floor: walk over it
    FILING_CABINET,  // office piece (see office.h): can be turned
    BAG,             // on the dining table: give it a point on the table
    LAMP,            // desk lamp + sculpture, on a desk with the top wall behind it (see office.h)
    SOFA,            // balcony (see furniture.h): can be turned
    ARMCHAIR,
    COFFEE_TABLE
};

// one row of the objects[] table
struct WorldObject {
    ObjectType  type;
    float       x, z;    // position on the floor (the CENTRE of the object)
    const char *name;    // shown to the player, 0 = can't be examined
    const char *text;    // what the player reads when examining it
    float       turn;    // degrees, only used by the kitchen pieces (see furniture.h)
                         // can be left out of a row, then it is 0
};

// how close (in metres) the player must be to examine an object
const float INTERACT_DISTANCE = 1.5f;

void drawWorld();
bool isBlocked(float x, float z, float radius);
const WorldObject *findNearby(float x, float z);

#endif
