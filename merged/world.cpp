#include <GL/glut.h>
#include <cmath>
#include "world.h"
#include "house.h"
#include "furniture.h"
#include "crime_scene.h"
#include "storage.h"
#include "office.h"
#include "characters.h"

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
    //  the desk: x 14.3..16.7, z 1.1..2.2. turned 180 so the boss sits on the top side
    { DESK,          15.5f,  1.65f,  0,                0,   180 },
    //  chair between the desk and the top wall, facing the room
    { CHAIR,         15.5f,  0.7f,   0,                0,   180 },
    //  monitor on the left end, turned 45 degrees toward the chair (180 - 45)
    { COMPUTER,      14.85f, 1.5f,   "Computer",       "The computer is still on.",   135 },
    //  lamp on the right end, its shadow lands on the top wall behind the chair
    { LAMP,          16.35f, 1.75f,  "Desk lamp",      "A brass desk lamp." },
    { BOOKSHELF,     18.2f,  0.29f,  "Bookshelf",      "Rows of old books." },
    //  the safe: right of the broken window, back against the top wall.
    //  the window frame ends at x = 12.76 -> safe from 12.8 to 13.4, centre x = 13.1
    //  inside face of the wall z = 0.1, the safe is 0.5 deep -> centre z = 0.35
    { SAFE,          20.6f,  2.0f,  "Safe",           "A black safe.", -90 },
    //  the filing cabinet: right of the safe (the safe ends at x = 13.4), back on the top wall
    //  it is 0.46 wide -> x 13.5..13.96, centre 13.73.   0.6 deep -> centre z = 0.1 + 0.3
    { FILING_CABINET, 13.73f, 0.4f,  "Filing cabinet", "A grey metal filing cabinet." },

    // --- crime scene (office) ---
    { CHALK_OUTLINE, 12.3f,  2.4f,   "Chalk outline",  "This is where the body was found." },
    { BROKEN_WINDOW, 12.0f,  0.1f,   "Broken window",  "The glass is on the outside of the room." },
    { BRACELET,      11.45f, 2.15f,  0,       0 },   // next to the outline's left hand

    // --- dining room ---
    //  the table in the middle of the room (x 3..21 -> 12, z 6.5..12 -> 9.25)
    //  a chair faces -Z with turn 0, so: below the table turn 0, above it 180,
    //  left end -90 (faces +X), right end 90 (faces -X)
    { RUG,           12.0f,  9.25f,  0,                0 },          // under the table (draw it first)
    { DINING_TABLE,  12.0f,  9.25f,  0,                0 },
    { BAG,           12.0f,  9.25f,  "Bag",            "A leather bag." },   // centre of the table
    //  the table is 3.2 x 1.4: its edges are x 10.4..13.6, z 8.55..9.95,
    //  every chair centre is 0.2 outside an edge
    { CHAIR,         11.2f,  8.35f,  0,                0,   180 },   // above the table (2)
    { CHAIR,         12.8f,  8.35f,  0,                0,   180 },
    { CHAIR,         11.2f, 10.15f,  0,                0 },          // below the table (2)
    { CHAIR,         12.8f, 10.15f,  0,                0 },
    { CHAIR,         10.2f,  9.25f,  0,                0,   -90 },   // left end
    { CHAIR,         13.8f,  9.25f,  0,                0,    90 },   // right end

    // --- balcony (x 0..3, z 0..12) ---
    //  sofa against the railing (x = 0), facing the house; the table in front of it,
    //  the armchair at the end of the table. the side near the house wall stays free
    { SOFA,          0.45f,  5.5f,   0,                0,    90 },
    { COFFEE_TABLE,  1.40f,  5.5f,   0,                0 },
    { ARMCHAIR,      1.40f,  6.9f,   0,                0,   180 },

    // --- plants ---
    { PLANT,          4.3f,  0.55f,  "plant1",                "text for plant 1" },   // entrance: left of the front door
    { PLANT,          7.7f,  0.55f,  "plant2",                "text for plant 2" },   // entrance: right of the front door
    { PLANT,         20.45f, 0.55f,  "plant3",                "text for plant 3" },   // office: top-right corner
    { PLANT,          3.55f, 11.45f, "plant4",                "text for plant 4" },   // dining room: bottom-left corner

    // --- kitchen ---
    //  top wall (inside face z = 6.6): pieces are 0.6 deep -> centre z = 6.9
    //  the corridor door is at x = 22..23.5, so the fridge starts right after it
    { FRIDGE,        24.3f,  6.95f,  "Fridge",         "Cold food, nothing strange... yet." },
    { CUPBOARD,      25.1f,  6.9f,   0,                0 },
    { CUPBOARD,      25.9f,  6.9f,   0,                0 },
    { KNIFE,         25.9f,  6.95f,  "Knife",          "A kitchen knife with blood on it.",   20 },   // on this cupboard's counter
    { CUPBOARD,      26.7f,  6.9f,   0,                0 },
    { CUPBOARD,      27.5f,  6.9f,   0,                0 },   // the corner one
    //  right wall (inside face x = 27.9): turned -90, so they look into the room (-X)
    //  centre x = 27.9 - 0.3 = 27.6, they start under the corner cupboard (z = 7.2)
    { CUPBOARD,      27.6f,  7.6f,   0,                0,   -90 },
    { CUPBOARD,      27.6f,  8.4f,   0,                0,   -90 },
    { OVEN,          27.6f,  9.2f,   "Oven",           "The oven is still warm.",   -90 },
    { CUPBOARD,      27.6f, 10.0f,   0,                0,   -90 },
    { CUPBOARD,      27.6f, 10.8f,   0,                0,   -90 },

    // --- storage ---
    //  the corridor door is at x = 25.5..27 on the bottom wall, keep that way free
    { BOX_PYRAMID,   21.65f, 0.4f,   0,                0 },   // top-left corner
    { BOX_PILE,      22.0f,  2.6f,   0,                0 },   // left wall
    { OPEN_BOX,      24.0f,  1.0f,   "Open box",       "An empty cardboard box." },
    { BREAKER,       26.8f,  0.1f,   "Breaker box",    "The main electricity switch of the house." },  // on the top wall
    { SCREWDRIVER,   23.98f, 1.02f,  "Screwdriver",    "A screwdriver inside the open box.",   35 },  // inside the open box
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
    {  1.20f,  0.55f },   // DESK          (2.4 x 1.1)
    {  0.23f,  0.23f },   // CHAIR         (0.45 x 0.45)
    {  0.00f,  0.00f },   // COMPUTER      (it is on the desk, the desk blocks)
    {  1.00f,  0.18f },   // BOOKSHELF     (2.0 x 0.36)
    {  0.27f,  0.27f },   // PLANT         (the pot)
    {  0.00f,  0.00f },   // CHALK_OUTLINE (on the floor, walk over it)
    {  0.00f,  0.00f },   // BROKEN_WINDOW (it is on the wall, the wall blocks)
    {  0.40f,  0.35f },   // FRIDGE        (0.8 x 0.7)
    {  0.40f,  0.30f },   // CUPBOARD      (0.8 x 0.6)
    {  0.40f,  0.30f },   // OVEN          (0.8 x 0.6)
    {  0.50f,  0.25f },   // BOX_PYRAMID   (1.0 x 0.5)
    {  0.75f,  0.45f },   // BOX_PILE      (1.5 x 0.9)
    {  0.25f,  0.20f },   // OPEN_BOX      (0.5 x 0.4)
    {  0.00f,  0.00f },   // BREAKER       (it is on the wall, the wall blocks)
    {  0.00f,  0.00f },   // SCREWDRIVER   (on the floor, walk over it)
    {  0.30f,  0.29f },   // SAFE          (0.6 x 0.5, + the 4 cm door in front)
    {  0.00f,  0.00f },   // BRACELET      (on the floor, walk over it)
    {  0.00f,  0.00f },   // KNIFE         (on the counter, the counter blocks)
    {  1.60f,  0.70f },   // DINING_TABLE  (3.2 x 1.4)
    {  0.00f,  0.00f },   // RUG           (on the floor, walk over it)
    {  0.23f,  0.30f },   // FILING_CABINET (0.46 x 0.6)
    {  0.00f,  0.00f },   // BAG           (on the table, the table blocks)
    {  0.00f,  0.00f },   // LAMP          (on the desk, the desk blocks)
    {  0.90f,  0.40f },   // SOFA          (1.8 x 0.8)
    {  0.45f,  0.40f },   // ARMCHAIR      (0.9 x 0.8)
    {  0.30f,  0.50f },   // COFFEE_TABLE  (0.6 x 1.0)
};


// draws ONE object: picks the right drawing function for its type
static void drawObject(const WorldObject &o)
{
    switch (o.type) {
        case DESK:          drawDesk(o.x, o.z, o.turn);     break;
        case CHAIR:                                     // turned with the 'turn' column:
            glPushMatrix();                             // move to the chair's place, turn there,
            glTranslatef(o.x, 0, o.z);                  // then draw it at (0, 0)
            glRotatef(o.turn, 0, 1, 0);
            drawChair(0, 0);
            glPopMatrix();
            break;
        case COMPUTER:      drawComputer(o.x, o.z, o.turn); break;
        case BOOKSHELF:     drawBookshelf(o.x, o.z);    break;
        case PLANT:         drawPlant(o.x, o.z);        break;
        case CHALK_OUTLINE: drawChalkOutline(o.x, o.z); break;
        case BROKEN_WINDOW: drawBrokenWindow(o.x, o.z); break;
        case FRIDGE:        drawFridge(o.x, o.z, o.turn);   break;
        case CUPBOARD:      drawCupboard(o.x, o.z, o.turn); break;
        case OVEN:          drawOven(o.x, o.z, o.turn);     break;
        case BOX_PYRAMID:   drawBoxPyramid(o.x, o.z, o.turn);   break;
        case BOX_PILE:      drawBoxPile(o.x, o.z, o.turn);      break;
        case OPEN_BOX:      drawOpenBox(o.x, o.z, o.turn);      break;
        case BREAKER:       drawBreaker(o.x, o.z, o.turn);      break;
        case SCREWDRIVER:   drawScrewdriver(o.x, o.z, o.turn);  break;
        case SAFE:          drawSafe(o.x, o.z, o.turn);         break;
        case BRACELET:      drawBracelet(o.x, o.z);             break;
        case KNIFE:         drawKnife(o.x, o.z, o.turn);        break;
        case DINING_TABLE:  drawDiningTable(o.x, o.z);          break;
        case RUG:           drawRug(o.x, o.z);                  break;
        case FILING_CABINET: drawFilingCabinet(o.x, o.z, o.turn); break;
        case BAG:           drawBag(o.x, o.z, o.turn);          break;
        case LAMP:          drawDeskLamp(o.x, o.z);             break;
        case SOFA:          drawSofa(o.x, o.z, o.turn, 0.90f);  break;
        case ARMCHAIR:      drawSofa(o.x, o.z, o.turn, 0.45f);  break;
        case COFFEE_TABLE:  drawCoffeeTable(o.x, o.z);          break;
    }
}

void drawWorld()
{
    for (int i = 0; i < NUM_OBJECTS; i++)
        drawObject(objects[i]);

    drawGardenBushes();   // furniture.cpp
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

    // the garden bushes: along the left, right and bottom edges of the garden
    if (z > 12 && (x < 0.95f + radius || x > 27.05f - radius || z > 17.05f - radius))
        return true;

    // 2) objects from the table above
    for (int i = 0; i < NUM_OBJECTS; i++) {
        const WorldObject &o = objects[i];
        float halfW = typeSize[o.type][0];
        float halfD = typeSize[o.type][1];
        if (halfW == 0 && halfD == 0)
            continue;                            // walkable, skip it

        // turned sideways (90 or -90 degrees)? then width and depth swap
        if (o.turn == 90 || o.turn == -90 || o.turn == 270) {
            float t = halfW;
            halfW = halfD;
            halfD = t;
        }

        if (x > o.x - halfW - radius && x < o.x + halfW + radius &&
            z > o.z - halfD - radius && z < o.z + halfD + radius)
            return true;
    }

    // 3) the NPCs: each one is a small square, 0.3 x 0.3
    for (int i = 0; i < 5; i++)
    if (fabsf(x - chars[i].x) < 0.15f + radius && fabsf(z - chars[i].z) < 0.15f + radius)
        return true;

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
