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
 *  BOOKSHELF  (back against the wall on its -Z side, open toward +Z)
 *
 *   front view:
 *   +--------------------------------+   <- top board
 *   | |[]|[][]|[]|[][][]|[]|[][]|[]| |
 *   |================================|   <- shelf board
 *   | |[][]|[]|[][]|[]|[][][]|[]|[]| |
 *   |================================|
 *   | |[]|[][][]|[]|[][]|[]|[][]|[]| |
 *   |================================|
 *   | |[][]|[]|[][]|[]|[]|[][][]|[]| |
 *   |################################|   <- base
 *   ^ side boards, and a back panel behind the books
 * ------------------------------------------------------------------- */

// 6 book colours
static const float bookColors[6][3] = {
    { 0.55f, 0.10f, 0.10f },   // dark red
    { 0.10f, 0.30f, 0.15f },   // green
    { 0.12f, 0.15f, 0.40f },   // navy blue
    { 0.60f, 0.45f, 0.15f },   // gold
    { 0.35f, 0.12f, 0.35f },   // purple
    { 0.20f, 0.20f, 0.20f },   // dark grey
};
static const float bookWidths[3]  = { 0.05f, 0.07f, 0.09f };   // thin, normal, thick
static const float bookHeights[3] = { 0.30f, 0.36f, 0.42f };   // short, normal, tall

void drawBookshelf(float x, float z)
{
    float halfW  = 1.0f;    // shelf is 2 m wide  (along X)
    float halfD  = 0.18f;   // shelf is 36 cm deep (along Z)
    float height = 2.2f;    // total height
    float board  = 0.04f;   // thickness of every board
    float baseH  = 0.10f;   // height of the base at the bottom
    int   levels = 4;       // number of shelves with books
    float gap    = (height - board - baseH) / levels;   // space for each shelf

    // ---- 1) the wooden frame ----
    glColor3f(0.30f, 0.17f, 0.08f);   // wood
    drawBox(x - halfW, 0,              z - halfD,  x + halfW,         baseH,  z + halfD);  // base
    drawBox(x - halfW, height - board, z - halfD,  x + halfW,         height, z + halfD);  // top
    drawBox(x - halfW, 0,              z - halfD,  x - halfW + board, height, z + halfD);  // left side
    drawBox(x + halfW - board, 0,      z - halfD,  x + halfW,         height, z + halfD);  // right side

    // the shelf boards between the levels (level 0 stands on the base)
    for (int s = 1; s < levels; s++) {
        float y = baseH + s * gap;
        drawBox(x - halfW, y - board, z - halfD,  x + halfW, y, z + halfD);
    }

    // back panel, a bit darker so the inside of the shelf looks deep
    glColor3f(0.20f, 0.11f, 0.05f);
    drawBox(x - halfW, 0, z - halfD,  x + halfW, height, z - halfD + board);

    // ---- 2) the books: fill every level from left to right ----
    float left  = x - halfW + board + 0.02f;   // first book starts here
    float right = x + halfW - board - 0.02f;   // stop before this
    float back  = z - halfD + board + 0.02f;   // books stand a bit away from the back panel
    float front = z + halfD - 0.04f;           // and a bit behind the front edge

    for (int s = 0; s < levels; s++) {
        float bottom = baseH + s * gap;        // books stand on this height
        float bx = left;
        int i = 0;                             // book number on this shelf

        while (true) {
            // pick width, height and colour with simple formulas that
            // look random (i / 2 and i / 3 break the repeating pattern)
            // I got this logic from CHATGPT to make differnt heights, widths and colors of books
            float w = bookWidths [(i + i / 2 + s) % 3];
            float h = bookHeights[(i * 2 + i / 3 + s) % 3];
            const float *c = bookColors[(i * 5 + i / 3 + s * 2) % 6];

            if (bx + w > right) break;         // shelf is full

            glColor3f(c[0], c[1], c[2]);
            drawBox(bx, bottom, back,  bx + w, bottom + h, front);

            bx += w + 0.005f;                  // tiny gap before the next book
            i++;
        }
    }
}


/* ======================================================================
 *  PLANT
 *
 *         .-~~~-.
 *        (       )      <- green bush: a sphere
 *         '-._.-'
 *        |=======|      <- darker rim at the top of the pot
 *         \     /       <- pot: a cylinder, wider at the top
 *          \___/
 * ====================================================================== */
void drawPlant(float x, float z)
{
    float potH = 0.45f;    // pot height

    // pot: narrower at the bottom (0.18) than at the top (0.25)
    glColor3f(0.75f, 0.40f, 0.18f);                 // terracotta orange
    drawCylinder(x, 0.0f, z, 0.18f, 0.25f, potH);

    // rim: a short, slightly wider ring at the top of the pot
    glColor3f(0.60f, 0.30f, 0.13f);                 // darker orange
    drawCylinder(x, potH - 0.08f, z, 0.26f, 0.27f, 0.08f);

    // soil: a thin dark disk just above the rim
    glColor3f(0.20f, 0.12f, 0.06f);
    drawCylinder(x, potH, z, 0.24f, 0.24f, 0.01f);

    // bush: a green ball sitting on the pot
    glColor3f(0.15f, 0.50f, 0.18f);
    drawSphere(x, potH + 0.3f, z, 0.37f);
}
