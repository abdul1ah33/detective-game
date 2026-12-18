#include <GL/glut.h>
#include "house.h"
#include "shapes.h"
#include "wall_decor.h"
#include "floor_decor.h"

/* ---------------------------------------------------------------------
 *  By changing the numbers here, you can reshape the house - nothing else needs
 *  to change.
 * ------------------------------------------------------------------- */

static const Room rooms[] = {
    //  name           x1     z1     x2     z2      floor colour
    // (keep the Office as rooms[1]: drawHouse() puts the wood floor on rooms[1])
    // (keep the Kitchen as rooms[5]: drawHouse() puts the tiles on rooms[5])
    { "Entrance",     3.0f,  0.0f, 10.0f,  4.5f,  0.55f, 0.50f, 0.45f },  // grey
    { "Office",      10.0f,  0.0f, 21.0f,  4.5f,  0.45f, 0.30f, 0.18f },  // dark wood
    { "Storage",     21.0f,  0.0f, 28.0f,  4.5f,  0.42f, 0.40f, 0.38f },  // concrete
    { "Corridor",     3.0f,  4.5f, 28.0f,  6.5f,  0.50f, 0.36f, 0.22f },  // wood
    { "Dining Room",  3.0f,  6.5f, 21.0f, 12.0f,  0.60f, 0.42f, 0.25f },  // light wood
    { "Kitchen",     21.0f,  6.5f, 28.0f, 12.0f,  0.75f, 0.75f, 0.72f },  // light tiles
    { "Balcony",      0.0f,  0.0f,  3.0f, 12.0f,  0.50f, 0.50f, 0.48f },  // stone
    { "Back Garden",  0.0f, 12.0f, 28.0f, 18.0f,  0.25f, 0.50f, 0.20f },  // grass green
};
static const int NUM_ROOMS = sizeof(rooms) / sizeof(rooms[0]);

static const Wall walls[] = {
    //   x1     z1     x2     z2    door?  from   to     (from/to = distance along the wall)
    // --- outside walls ---
    {  3.0f,  0.0f, 28.0f,  0.0f,  true,  2.0f, 4.0f },  // top: FRONT DOOR of the entrance (x = 5..7)
    {  3.0f, 12.0f, 28.0f, 12.0f,  true,  5.0f, 7.0 },  // bottom (back garden side)
    { 28.0f,  0.0f, 28.0f, 12.0f,  false, 0,    0    },  // right
    // left wall: split into 3 pieces, because one wall row can only have one door
    {  3.0f,  0.0f,  3.0f,  4.5f,  true,  1.5f, 3.0f },  // entrance | balcony     (door at z = 1.5..3)
    {  3.0f,  4.5f,  3.0f,  6.5f,  false, 0,    0    },  // corridor | balcony     (no door)
    {  3.0f,  6.5f,  3.0f, 12.0f,  true,  2.0f, 3.5f },  // dining room | balcony  (door at z = 8.5..10)
    // (the balcony's own outside edges have no walls, only a railing)

    // --- walls between the top rooms ---
    { 10.0f,  0.0f, 10.0f,  4.5f,  true,  2.5f, 4.0f },  // entrance | office  (door at z = 2.5..4)
    { 21.0f,  0.0f, 21.0f,  4.5f,  false, 0,    0    },  // office   | storage

    // --- top wall of the corridor: one piece per room, each with its door ---
    {  3.0f,  4.5f, 10.0f,  4.5f,  true,  1.0f, 2.5f },  // entrance door (x = 4..5.5)
    { 10.0f,  4.5f, 21.0f,  4.5f,  true,  8.5f, 10.0f }, // office door   (x = 18.5..20)
    { 21.0f,  4.5f, 28.0f,  4.5f,  true,  4.5f, 6.0f },  // storage door  (x = 25.5..27)

    // --- bottom wall of the corridor (doors NOT opposite the top doors) ---
    {  3.0f,  6.5f, 21.0f,  6.5f,  true,  9.0f, 10.5f }, // dining door   (x = 12..13.5)
    { 21.0f,  6.5f, 28.0f,  6.5f,  true,  1.0f, 2.5f },  // kitchen door  (x = 22..23.5)

    // --- wall between the bottom rooms ---
    { 21.0f,  6.5f, 21.0f, 12.0f,  true,  2.0f, 3.5f },  // dining | kitchen   (door at z = 8.5..10)
};
static const int NUM_WALLS = sizeof(walls) / sizeof(walls[0]);

/* ---------------------------------------------------------------------
 *  WALL DRAWING
 * ------------------------------------------------------------------- */

// Draws one piece of a wall: from distance a to distance b along the wall,
// from height yBottom to yTop.
// mn el a5er blockaya wall kda mn 8er door wla ay 7aga
static void drawWallPiece(const Wall &w, float a, float b, float yBottom, float yTop)
{
    float t = WALL_THICKNESS / 2;

    if (w.z1 == w.z2) {
        // horizontal wall on the plan: it runs along X
        drawBox(w.x1 + a, yBottom, w.z1 - t,
                w.x1 + b, yTop,    w.z1 + t);
    } else {
        // vertical wall on the plan: it runs along Z
        drawBox(w.x1 - t, yBottom, w.z1 + a,
                w.x1 + t, yTop,    w.z1 + b);
    }
}

// hena b2a I am using el fn el fatet to draw 3 different walls w leave a gap for el door
// in case door = true asln
// otherwise hyrsem blockaya wall kamla
// yBottom / yTop = which horizontal band of the wall to draw
// (e.g. 0 -> 1 for the lower wood part, 1 -> WALL_HEIGHT for the upper part)
static void drawWall(const Wall &w, float yBottom, float yTop)
{
    // length of the wall (one of the two differences is zero) ahhhhhhhhhh my brain is melting
    float length = (w.x2 - w.x1) + (w.z2 - w.z1);

    // to get start of the wall and the end
    float start = -WALL_THICKNESS / 2;
    float end   = length + WALL_THICKNESS / 2;

    if (!w.hasDoor) {
        drawWallPiece(w, start, end, yBottom, yTop);
    } else {
        //  [ piece before door ][ door opening ][ piece after door ]
        //                       [   lintel     ]   <- the bit above the door
        drawWallPiece(w, start,    w.doorFrom, yBottom, yTop);
        drawWallPiece(w, w.doorTo, end,        yBottom, yTop);

        // the lintel only exists above DOOR_HEIGHT, so only draw it
        // if this band reaches above the door
        if (yTop > DOOR_HEIGHT) {
            float lintelBottom = (yBottom > DOOR_HEIGHT) ? yBottom : DOOR_HEIGHT;
            drawWallPiece(w, w.doorFrom, w.doorTo, lintelBottom, yTop);
        }
    }
}

/* ---------------------------------------------------------------------
 *  BALCONY RAILING
 *
 *  The balcony (x 0 -> 3, z 0 -> 12) has no walls on its 3 outside edges.
 *  Instead: a low railing = thin posts every 0.5 m + one rail on top.
 *
 *     ==========================   <- rail (1 m high)
 *     |  |  |  |  |  |  |  |  |    <- posts
 * ------------------------------------------------------------------- */
static void drawBalconyRailing()
{
    float h    = 1.0f;    // railing height
    float post = 0.06f;   // posts are 6 cm x 6 cm
    float rail = 0.08f;   // the top rail is 8 cm thick

    glColor3f(0.15f, 0.12f, 0.10f);   // dark iron

    // top edge (z = 0) and bottom edge (z = 12): posts along X
    for (float x = 0.0f; x <= 3.0f; x += 0.5f) {
        drawBox(x - post / 2, 0, 0.0f  - post / 2,  x + post / 2, h, 0.0f  + post / 2);
        drawBox(x - post / 2, 0, 12.0f - post / 2,  x + post / 2, h, 12.0f + post / 2);
    }
    // left edge (x = 0): posts along Z
    for (float z = 0.5f; z < 12.0f; z += 0.5f)
        drawBox(0.0f - post / 2, 0, z - post / 2,  0.0f + post / 2, h, z + post / 2);

    // the 3 rails on top of the posts
    drawBox(0.0f - rail / 2, h - rail, 0.0f  - rail / 2,  3.0f,           h, 0.0f  + rail / 2);  // top edge
    drawBox(0.0f - rail / 2, h - rail, 12.0f - rail / 2,  3.0f,           h, 12.0f + rail / 2);  // bottom edge
    drawBox(0.0f - rail / 2, h - rail, 0.0f,              0.0f + rail / 2, h, 12.0f);             // left edge
}

/* ---------------------------------------------------------------------
 *  PUBLIC FUNCTIONS
 * ------------------------------------------------------------------- */

void drawHouse()
{
    // floors - a very thin box for each room
    for (int i = 0; i < NUM_ROOMS; i++) {
        const Room &r = rooms[i];
        glColor3f(r.r, r.g, r.b);
        drawBox(r.x1, -0.05f, r.z1, r.x2, 0.0f, r.z2);
    }

    // office floor - wooden planks on top of it (see floor_decor.cpp)
    // rooms[1] is the Office, so the planks cover exactly that room
    drawWoodFloor(rooms[1].x1, rooms[1].z1, rooms[1].x2, rooms[1].z2);

    // kitchen floor - cream / dark red tiles on top of it (see floor_decor.cpp)
    // rooms[5] is the Kitchen
    drawTileFloor(rooms[5].x1, rooms[5].z1, rooms[5].x2, rooms[5].z2);

    // walls - lower part (floor -> 1 m): dark wood brown
    glColor3f(0.30f, 0.15f, 0.07f);
    for (int i = 0; i < NUM_WALLS; i++)
        drawWall(walls[i], 0.0f, 1.0f);

    // walls - brick lines on the lower part (see wall_decor.cpp)
    drawBricks(walls, NUM_WALLS);

    // walls - upper part (1 m -> top): burgundy
    glColor3f(0.37f, 0.11f, 0.15f);
    for (int i = 0; i < NUM_WALLS; i++)
        drawWall(walls[i], 1.0f, WALL_HEIGHT);

    // walls - gold diamonds on the upper part (see wall_decor.cpp)
    drawDiamonds(walls, NUM_WALLS);

    // the balcony's railing (instead of walls)
    drawBalconyRailing();
}

// el function di chatgpt cuz bgd ana bakrah el strings fl C w zehe2t w
// w msh mohtam bl strings, da eh el shalal da!!
/*
void drawRoomLabels()
{
    glDisable(GL_LIGHTING);
    glColor3f(1, 1, 1);
    for (int i = 0; i < NUM_ROOMS; i++) {
        const Room &r = rooms[i];
        float cx = (r.x1 + r.x2) / 2;
        float cz = (r.z1 + r.z2) / 2;
        glRasterPos3f(cx - 1.0f, 0.1f, cz);
        for (const char *c = r.name; *c; c++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
    glEnable(GL_LIGHTING);
}
*/

/* ---------------------------------------------------------------------
 *  COLLISION WITH WALLS  (used by isBlocked() in world.cpp)
 *
 *  For every wall in walls[] we work in "wall coordinates":
 *    along  = how far along the wall the point is
 *    across = how far the point is from the wall's middle line
 *  The point touches the wall if it is close enough across it and
 *  within its length - unless it is inside the door opening.
 * ------------------------------------------------------------------- */
bool hitsWall(float x, float z, float radius)
{
    float t = WALL_THICKNESS / 2 + radius;   // how close is "touching"

    for (int i = 0; i < NUM_WALLS; i++) {
        const Wall &w = walls[i];
        float length = (w.x2 - w.x1) + (w.z2 - w.z1);
        float along, across;

        if (w.z1 == w.z2) { along = x - w.x1;  across = z - w.z1; }   // wall runs along X
        else              { along = z - w.z1;  across = x - w.x1; }   // wall runs along Z

        if (across < -t || across > t)        continue;   // too far from the wall
        if (along < -t || along > length + t) continue;   // past the ends of the wall

        // inside the door opening (with room for the body) -> you can walk through
        if (w.hasDoor && along > w.doorFrom + radius && along < w.doorTo - radius)
            continue;

        return true;
    }

    // balcony railing: left edge (x = 0) and the top/bottom edges (z = 0, z = 12)
    if (x < 3.0f && z <= 12.0f) {
        if (x - radius < 0.05f)                       return true;
        if (z - radius < 0.05f || z + radius > 11.95f) return true;
    }
    return false;
}
