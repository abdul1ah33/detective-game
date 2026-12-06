#include <GL/glut.h>
#include "furniture.h"
#include "shapes.h"


// 7ases an raga3t at3alem drawing projection tany lol
/* ---------------------------------------------------------------------
 *  DESK
 *
 *   side view:                    top view:
 *    ________________              +--------------+
 *   |________________|  <- top     |o            o|  o = legs
 *    |              |              |              |
 *    |              |  <- legs     |o            o|
 *                                  +--------------+
 * ------------------------------------------------------------------- */
void drawDesk(float x, float z)
{
    float halfW = 0.8f;    // desk is 1.6 m wide  (along X)
    float halfD = 0.4f;    // desk is 0.8 m deep  (along Z)
    float top   = 0.04f;   // thickness of the desk top
    float leg   = 0.06f;   // legs are 6 cm x 6 cm

    glColor3f(0.40f, 0.24f, 0.12f);   // wood

    // the top: a flat box whose upper surface is at DESK_HEIGHT
    drawBox(x - halfW, DESK_HEIGHT - top, z - halfD,
            x + halfW, DESK_HEIGHT,       z + halfD);

    // 4 legs, one in each corner, from the floor up to the top
    float legTop = DESK_HEIGHT - top;
    drawBox(x - halfW,       0, z - halfD,         x - halfW + leg, legTop, z - halfD + leg);  // back left
    drawBox(x + halfW - leg, 0, z - halfD,         x + halfW,       legTop, z - halfD + leg);  // back right
    drawBox(x - halfW,       0, z + halfD - leg,   x - halfW + leg, legTop, z + halfD);        // front left
    drawBox(x + halfW - leg, 0, z + halfD - leg,   x + halfW,       legTop, z + halfD);        // front right
}

/* ---------------------------------------------------------------------
 *  CHAIR
 *
 *   side view:
 *            |  |   <- backrest (on the +Z side)
 *            |  |
 *    ________|__|
 *   |___________|   <- seat
 *    |         |
 *    |         |    <- legs
 * ------------------------------------------------------------------- */
void drawChair(float x, float z)
{
    float half    = 0.225f;   // seat is 45 cm x 45 cm
    float seatY   = 0.45f;    // height of the seat surface
    float seat    = 0.05f;    // seat thickness
    float leg     = 0.04f;    // legs are 4 cm x 4 cm
    float backTop = 0.95f;    // top of the backrest
    float back    = 0.04f;    // backrest thickness

    glColor3f(0.30f, 0.18f, 0.09f);   // darker wood

    // the seat
    drawBox(x - half, seatY - seat, z - half,
            x + half, seatY,        z + half);

    // 4 legs
    float legTop = seatY - seat;
    drawBox(x - half,       0, z - half,         x - half + leg, legTop, z - half + leg);
    drawBox(x + half - leg, 0, z - half,         x + half,       legTop, z - half + leg);
    drawBox(x - half,       0, z + half - leg,   x - half + leg, legTop, z + half);
    drawBox(x + half - leg, 0, z + half - leg,   x + half,       legTop, z + half);

    // the backrest: a thin upright board on the +Z edge of the seat
    drawBox(x - half, seatY,   z + half - back,
            x + half, backTop, z + half);
}

/* ---------------------------------------------------------------------
 *  COMPUTER  (sits on the desk whose centre is x, z)
 *
 *   front view:
 *    +-----------+
 *    | +-------+ |   <- monitor frame (dark grey)
 *    | | screen| |   <- screen (blue), a bit in front of the frame
 *    | +-------+ |
 *    +-----------+
 *         ||         <- stand
 *       ======       <- stand base
 *   [ keyboard ]
 * ------------------------------------------------------------------- */
void drawComputer(float x, float z)
{
    float y  = DESK_HEIGHT;   // everything on the desk starts at the desk top
    float mz = z - 0.15f;     // monitor stands near the back of the desk

    // stand: a flat base and a thin neck
    glColor3f(0.15f, 0.15f, 0.15f);
    drawBox(x - 0.10f, y,         mz - 0.08f,   x + 0.10f, y + 0.02f, mz + 0.08f);  // base
    drawBox(x - 0.03f, y + 0.02f, mz - 0.02f,   x + 0.03f, y + 0.14f, mz + 0.02f);  // neck

    // monitor frame
    glColor3f(0.10f, 0.10f, 0.10f);
    drawBox(x - 0.28f, y + 0.12f, mz - 0.02f,   x + 0.28f, y + 0.48f, mz + 0.02f);

    // screen: slightly smaller than the frame and sticking out 5 mm in
    glColor3f(0.20f, 0.35f, 0.60f);
    drawBox(x - 0.25f, y + 0.15f, mz + 0.02f,   x + 0.25f, y + 0.45f, mz + 0.025f);

    // keyboard: a flat box in front of the monitor
    glColor3f(0.20f, 0.20f, 0.20f);
    drawBox(x - 0.22f, y, z + 0.10f,   x + 0.22f, y + 0.02f, z + 0.25f);

    // PC case: right on the ground
    glColor3f(0.12f, 0.12f, 0.12f);
    drawBox(x + 0.45f, 0, z - 0.25f,   x + 0.65f, 0.45f, z + 0.20f);
}

/* ---------------------------------------------------------------------
 *  OFFICE  (room goes from x 7 -> 24 and z 0 -> 5)
 *  Change the numbers here to move things around.
 * ------------------------------------------------------------------- */
void drawOfficeFurniture()
{
    float deskX = 15.5f;   // middle of the office, left-right
    float deskZ = 1.2f;    // close to the top (north) wall

    drawDesk(deskX, deskZ);
    drawComputer(deskX, deskZ);
    drawChair(deskX, deskZ + 0.85f);   // in front of the desk
}
