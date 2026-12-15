#include <GL/glut.h>
#include <cmath>
#include "furniture.h"
#include "shapes.h"


// 7ases an raga3t at3alem drawing projection tany lol
/* ---------------------------------------------------------------------
 *  DESK  (a big manager desk: thick top on two drawer blocks)
 *
 *   top view (turn 0, you sit on the +Z side):
 *    +--------------------------+
 *    |######|   panel    |######|   <- panel at the back
 *    |######|            |######|
 *    |######|  [ pad ]   |######|   ### = drawer blocks
 *    +--------------------------+
 *            (you sit here)
 * ------------------------------------------------------------------- */
void drawDesk(float x, float z, float turn)
{
    float halfW = 1.2f;    // 2.4 m wide  (along X)
    float halfD = 0.55f;   // 1.1 m deep  (along Z)
    float top   = 0.05f;   // thick top
    float ped   = 0.45f;   // width of a drawer block
    float under = DESK_HEIGHT - top;

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    // the top
    glColor3f(0.40f, 0.24f, 0.12f);
    drawBox(-halfW, under, -halfD,  halfW, DESK_HEIGHT, halfD);

    // 2 drawer blocks, a bit inside the top's edge
    glColor3f(0.32f, 0.18f, 0.08f);
    drawBox(-halfW + 0.03f, 0, -halfD + 0.03f,  -halfW + 0.03f + ped, under, halfD - 0.03f);
    drawBox( halfW - 0.03f - ped, 0, -halfD + 0.03f,  halfW - 0.03f, under, halfD - 0.03f);

    // the back panel between them
    drawBox(-halfW + 0.03f + ped, 0.25f, -halfD + 0.03f,  halfW - 0.03f - ped, under, -halfD + 0.06f);

    // 3 drawers on each block, on your side (+Z)
    float dh = under / 3;
    for (int side = -1; side <= 1; side += 2) {
        float cx = side * (halfW - 0.03f - ped / 2);    // middle of this block
        for (int i = 0; i < 3; i++) {
            float y0 = i * dh;
            glColor3f(0.40f, 0.24f, 0.12f);             // drawer front
            drawBox(cx - ped / 2 + 0.03f, y0 + 0.03f, halfD - 0.03f,
                    cx + ped / 2 - 0.03f, y0 + dh - 0.03f, halfD - 0.02f);
            glColor3f(0.80f, 0.65f, 0.25f);             // brass handle
            drawBox(cx - 0.06f, y0 + dh - 0.09f, halfD - 0.02f,
                    cx + 0.06f, y0 + dh - 0.07f, halfD + 0.005f);
        }
    }

    // green leather pad where you write
    glColor3f(0.08f, 0.25f, 0.15f);
    drawBox(-0.45f, DESK_HEIGHT, 0.05f,  0.45f, DESK_HEIGHT + 0.005f, 0.45f);

    // PC tower on the floor, next to the right drawer block
    glColor3f(0.12f, 0.12f, 0.12f);
    drawBox(halfW - 0.05f - ped - 0.22f, 0, -0.15f,  halfW - 0.05f - ped, 0.45f, 0.35f);

    glPopMatrix();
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
void drawComputer(float x, float z, float turn)
{
    float y  = DESK_HEIGHT;   // everything on the desk starts at the desk top
    float mz = -0.15f;        // monitor stands behind the keyboard

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);   // turn the whole thing (monitor + keyboard)

    // stand: a flat base and a thin neck
    glColor3f(0.15f, 0.15f, 0.15f);
    drawBox(-0.10f, y,         mz - 0.08f,   0.10f, y + 0.02f, mz + 0.08f);  // base
    drawBox(-0.03f, y + 0.02f, mz - 0.02f,   0.03f, y + 0.14f, mz + 0.02f);  // neck

    // monitor frame
    glColor3f(0.10f, 0.10f, 0.10f);
    drawBox(-0.28f, y + 0.12f, mz - 0.02f,   0.28f, y + 0.48f, mz + 0.02f);

    // screen: slightly smaller than the frame and sticking out 5 mm
    glColor3f(0.20f, 0.35f, 0.60f);
    drawBox(-0.25f, y + 0.15f, mz + 0.02f,   0.25f, y + 0.45f, mz + 0.025f);

    // keyboard in front of the monitor
    glColor3f(0.20f, 0.20f, 0.20f);
    drawBox(-0.22f, y, 0.10f,   0.22f, y + 0.02f, 0.25f);

    glPopMatrix();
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


/* ======================================================================
 *  KITCHEN
 *
 *  The kitchen pieces can be turned, so they are drawn a bit differently:
 *  we MOVE the origin to (x, 0, z) and TURN it with glRotatef, then draw
 *  the piece around (0, 0, 0) as if it had its back on the -Z side.
 *  glPushMatrix / glPopMatrix undo the move + turn afterwards.
 *
 *  Inside these functions:  -Z = back (wall side),  +Z = front (room side)
 * ====================================================================== */

// the front face of a cupboard / oven is at z = +FRONT (in local coordinates)
static const float FRONT = CUPBOARD_DEPTH / 2;

// the worktop that sits on every cupboard: a little thicker and it sticks
// out 2 cm at the front, like a real kitchen counter
static void drawWorktop(float halfW)
{
    glColor3f(0.85f, 0.83f, 0.78f);   // light stone
    drawBox(-halfW, COUNTER_HEIGHT - 0.04f, -FRONT,
             halfW, COUNTER_HEIGHT,          FRONT + 0.02f);
}

/* ---------------------------------------------------------------------
 *  FRIDGE
 *
 *   front view:
 *    +-----------+
 *    |  freezer  |   <- small door on top
 *    |          ||   <- handle
 *    |===========|   <- dark gap between the doors
 *    |           |
 *    |   fridge ||   <- big door below
 *    |           |
 *    +-----------+
 * ------------------------------------------------------------------- */
void drawFridge(float x, float z, float turn)
{
    float halfW  = 0.40f;   // 0.8 m wide
    float halfD  = 0.35f;   // 0.7 m deep
    float height = 1.80f;
    float split  = 1.25f;   // height of the line between the two doors
    float f      = halfD;   // front face

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    // body
    glColor3f(0.92f, 0.92f, 0.92f);   // white (a little grey so lighting still shows the edges)
    drawBox(-halfW, 0, -halfD,  halfW, height, halfD);

    // dark gap between the freezer and the fridge door, 5 mm in front
    glColor3f(0.25f, 0.25f, 0.25f);
    drawBox(-halfW, split - 0.01f, f,  halfW, split + 0.01f, f + 0.005f);

    // two handles on the right side of the doors, sticking out 3 cm
    glColor3f(0.60f, 0.60f, 0.62f);   // metal grey
    drawBox(halfW - 0.08f, split + 0.10f, f,  halfW - 0.05f, split + 0.40f, f + 0.03f);  // freezer
    drawBox(halfW - 0.08f, split - 0.55f, f,  halfW - 0.05f, split - 0.10f, f + 0.03f);  // fridge

    // small grey base at the bottom (the vent)
    glColor3f(0.35f, 0.35f, 0.35f);
    drawBox(-halfW + 0.03f, 0.02f, f,  halfW - 0.03f, 0.10f, f + 0.005f);

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  CUPBOARD
 *
 *   front view:
 *    =============     <- worktop
 *    +-----+-----+
 *    |    -|-    |     <- two doors, a handle on each, near the middle
 *    |     |     |
 *    +-----+-----+
 *    |___________|     <- dark kick board at the bottom
 * ------------------------------------------------------------------- */
void drawCupboard(float x, float z, float turn)
{
    float halfW = CUPBOARD_WIDTH / 2;
    float kick  = 0.10f;                       // kick board height
    float top   = COUNTER_HEIGHT - 0.04f;      // under the worktop

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    // dark kick board, set back a bit so your feet fit under the doors
    glColor3f(0.20f, 0.12f, 0.06f);
    drawBox(-halfW, 0, -FRONT,  halfW, kick, FRONT - 0.05f);

    // body
    glColor3f(0.55f, 0.15f, 0.12f);   // red-brown wood, like your sketch
    drawBox(-halfW, kick, -FRONT,  halfW, top, FRONT);

    // the line between the two doors
    glColor3f(0.30f, 0.08f, 0.06f);
    drawBox(-0.005f, kick + 0.02f, FRONT,  0.005f, top - 0.02f, FRONT + 0.005f);

    // handles: short horizontal bars near the top, one on each door
    glColor3f(0.70f, 0.70f, 0.72f);
    drawBox(-0.12f, top - 0.10f, FRONT,  -0.04f, top - 0.08f, FRONT + 0.03f);
    drawBox( 0.04f, top - 0.10f, FRONT,   0.12f, top - 0.08f, FRONT + 0.03f);

    drawWorktop(halfW);

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  OVEN  (same size as a cupboard, so it fits in the row)
 *
 *   top view (cooktop):        front view:
 *    +-----------+              +-----------------+
 *    |  (O)  (O) |              | o  o  o  o      |  <- yellow knobs
 *    |           |              |  +-----------+  |
 *    |  (O)  (O) |              |  |   glass   |  |  <- grey window
 *    +-----------+              |  +-----------+  |
 *                               +-----------------+   (black front)
 * ------------------------------------------------------------------- */
void drawOven(float x, float z, float turn)
{
    float halfW = CUPBOARD_WIDTH / 2;
    float h     = COUNTER_HEIGHT;
    float f     = FRONT;

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    // body: black
    glColor3f(0.06f, 0.06f, 0.06f);
    drawBox(-halfW, 0, -FRONT,  halfW, h - 0.02f, FRONT);

    // cooktop: a grey plate on top
    glColor3f(0.50f, 0.50f, 0.50f);
    drawBox(-halfW, h - 0.02f, -FRONT,  halfW, h, FRONT);

    // 4 burners: flat black disks on the cooktop (2 x 2)
    glColor3f(0.05f, 0.05f, 0.05f);
    drawCylinder(-0.18f, h, -0.13f, 0.10f, 0.10f, 0.01f);   // back left
    drawCylinder( 0.18f, h, -0.13f, 0.10f, 0.10f, 0.01f);   // back right
    drawCylinder(-0.18f, h,  0.13f, 0.10f, 0.10f, 0.01f);   // front left
    drawCylinder( 0.18f, h,  0.13f, 0.10f, 0.10f, 0.01f);   // front right

    // 4 yellow knobs in a row on the top-left of the front,
    // half of each ball sticks out of the front face
    glColor3f(1.0f, 0.85f, 0.0f);
    for (int i = 0; i < 4; i++)
        drawSphere(-0.30f + i * 0.11f, h - 0.10f, f, 0.035f);

    // grey glass window of the oven door
    glColor3f(0.45f, 0.45f, 0.45f);
    drawBox(-0.30f, 0.12f, f,  0.30f, h - 0.22f, f + 0.005f);

    // door handle: a metal bar above the window
    glColor3f(0.70f, 0.70f, 0.72f);
    drawBox(-0.25f, h - 0.19f, f,  0.25f, h - 0.17f, f + 0.03f);

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  DINING TABLE  (same idea as the desk, just bigger, + a cloth runner)
 *
 *   top view:
 *    +----------------------------------+
 *    |o                                o|    o = legs
 *    |  ==============================  |    = = red cloth runner
 *    |o                                o|
 *    +----------------------------------+
 * ------------------------------------------------------------------- */
void drawDiningTable(float x, float z)
{
    float halfW = 1.6f;    // table is 3.2 m wide (along X)
    float halfD = 0.7f;    // table is 1.4 m deep (along Z)
    float h     = DINING_TABLE_HEIGHT;   // height of the table top (see furniture.h)
    float top   = 0.05f;   // thickness of the table top
    float leg   = 0.08f;   // legs are 8 cm x 8 cm
    float in    = 0.08f;   // legs stand 8 cm in from the corners

    glColor3f(0.45f, 0.28f, 0.14f);   // wood

    // the top: its upper surface is at h
    drawBox(x - halfW, h - top, z - halfD,
            x + halfW, h,       z + halfD);

    // 4 legs
    float legTop = h - top;
    drawBox(x - halfW + in,       0, z - halfD + in,         x - halfW + in + leg, legTop, z - halfD + in + leg);  // back left
    drawBox(x + halfW - in - leg, 0, z - halfD + in,         x + halfW - in,       legTop, z - halfD + in + leg);  // back right
    drawBox(x - halfW + in,       0, z + halfD - in - leg,   x - halfW + in + leg, legTop, z + halfD - in);        // front left
    drawBox(x + halfW - in - leg, 0, z + halfD - in - leg,   x + halfW - in,       legTop, z + halfD - in);        // front right

    // the cloth runner: a thin red strip along the middle, 2 mm above the top
    glColor3f(0.55f, 0.12f, 0.12f);
    drawBox(x - halfW + 0.2f, h, z - 0.15f,
            x + halfW - 0.2f, h + 0.002f, z + 0.15f);
}

/* ---------------------------------------------------------------------
 *  RUG (flat on the floor, under the dining table)
 *
 *   top view:
 *    +------------------------------+   <- dark red border
 *    | +--------------------------+ |   <- thin gold line
 *    | |   |                  |   | |   <- red middle, with a gold
 *    | |   |                  |   | |      line across each end
 *    | +--------------------------+ |
 *    +------------------------------+
 *
 *  Every layer is 2 mm higher than the one under it, so they don't flicker.
 * ------------------------------------------------------------------- */
void drawRug(float x, float z)
{
    float hw = 3.0f, hd = 1.8f;     // half width, half depth: 6.0 x 3.6

    glColor3f(0.35f, 0.06f, 0.06f);                                    // dark red border
    drawBox(x - hw, 0.0f, z - hd,  x + hw, 0.004f, z + hd);

    glColor3f(0.80f, 0.62f, 0.25f);                                    // gold line
    drawBox(x - hw + 0.15f, 0.004f, z - hd + 0.15f,  x + hw - 0.15f, 0.006f, z + hd - 0.15f);

    glColor3f(0.60f, 0.12f, 0.10f);                                    // red middle
    drawBox(x - hw + 0.20f, 0.006f, z - hd + 0.20f,  x + hw - 0.20f, 0.008f, z + hd - 0.20f);

    glColor3f(0.80f, 0.62f, 0.25f);                                    // gold lines across the ends
    drawBox(x - hw + 0.45f, 0.008f, z - hd + 0.20f,  x - hw + 0.50f, 0.010f, z + hd - 0.20f);
    drawBox(x + hw - 0.50f, 0.008f, z - hd + 0.20f,  x + hw - 0.45f, 0.010f, z + hd - 0.20f);
}

/* ---------------------------------------------------------------------
 *  BAG (on the dining table)
 *
 *   front view:        _||_          <- gold handle
 *                    /      \        <- round top: a cylinder lying on its side
 *                   |---[]---|       <- gold clasp in the front
 *                   |        |       <- the body: a box
 *                   +--------+
 *
 *  The cylinder's middle line is on the top edge of the box, so its
 *  bottom half is hidden inside the box and only the round top shows.
 * ------------------------------------------------------------------- */
void drawBag(float x, float z, float turn)
{
    float hw = 0.35f, hd = 0.20f;   // half length, half depth: 0.7 x 0.4
    float h  = 0.27f;               // height of the box part

    glPushMatrix();
    glTranslatef(x, DINING_TABLE_HEIGHT, z);   // it stands on the table
    glRotatef(turn, 0, 1, 0);

    glColor3f(0.12f, 0.08f, 0.06f);            // dark leather
    drawBox(-hw, 0, -hd,  hw, h, hd);          // the body

    // the round top: drawCylinder stands up (+Y), so turn it to lie along +X
    glPushMatrix();
    glTranslatef(-hw, h, 0);                   // start at the left end, on the top edge
    glRotatef(-90, 0, 0, 1);                   // +Y now points along +X
    drawCylinder(0, 0, 0,  hd, hd, 2 * hw);    // the tube, closed at the right end
    drawCylinder(0, 0, 0,  hd, hd, 0.001f);    // a flat circle to close the left end
    glPopMatrix();

    glColor3f(0.75f, 0.60f, 0.20f);            // gold
    float top = h + hd;                        // top of the round part
    drawBox(-0.10f, top - 0.02f, -0.015f,  -0.08f, top + 0.10f, 0.015f);   // handle: left
    drawBox( 0.08f, top - 0.02f, -0.015f,   0.10f, top + 0.10f, 0.015f);   //         right
    drawBox(-0.10f, top + 0.08f, -0.015f,   0.10f, top + 0.10f, 0.015f);   //         top bar
    drawBox(-0.03f, h - 0.03f, hd,  0.03f, h + 0.03f, hd + 0.01f);         // clasp in the front

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  FLOWER BUSH: 3 green balls + 6 small flowers on the big one
 * ------------------------------------------------------------------- */

// 4 flower colours: red, pink, yellow, white
static const float flowerColors[4][3] = {
    { 0.85f, 0.10f, 0.12f },
    { 0.95f, 0.50f, 0.70f },
    { 0.98f, 0.85f, 0.15f },
    { 0.97f, 0.97f, 0.95f },
};

static void drawFlowerBush(float x, float z, int colour)
{
    // the bush
    glColor3f(0.13f, 0.42f, 0.14f);
    drawSphere(x,         0.30f, z,         0.40f);   // big one in the middle
    drawSphere(x - 0.22f, 0.22f, z + 0.10f, 0.28f);   // smaller ones on the sides
    drawSphere(x + 0.22f, 0.24f, z - 0.08f, 0.30f);

    // the flowers: 6 small balls on the big one
    glColor3fv(flowerColors[colour]);
    drawSphere(x + 0.35f, 0.50f, z,          0.05f);
    drawSphere(x + 0.12f, 0.64f, z + 0.20f,  0.05f);
    drawSphere(x - 0.18f, 0.50f, z + 0.31f,  0.05f);
    drawSphere(x - 0.24f, 0.64f, z,          0.05f);
    drawSphere(x - 0.18f, 0.50f, z - 0.31f,  0.05f);
    drawSphere(x + 0.12f, 0.64f, z - 0.20f,  0.05f);
}

void drawGardenBushes()
{
    for (int i = 0; i < 28; i++)                           // bottom edge
        drawFlowerBush(0.5f + i, 17.5f, i % 4);

    for (int i = 0; i < 5; i++) {                          // left and right edges
        drawFlowerBush( 0.5f, 12.5f + i, (i + 1) % 4);     // (the corners are done above)
        drawFlowerBush(27.5f, 12.5f + i, (i + 2) % 4);
    }
}

/* ---------------------------------------------------------------------
 *  SOFA / ARMCHAIR  (same function, only the width changes)
 *
 *   front view:   +--+-----------------+--+
 *                 |  | [pillow]  [pil] |  |   <- back + pillows
 *                 |  |=================|  |   <- seat cushion
 *                 +--+-----------------+--+   <- arms on the sides
 *                  ''                   ''    <- short legs
 * ------------------------------------------------------------------- */
void drawSofa(float x, float z, float turn, float halfW)
{
    float hw = halfW;
    float d  = 0.4f;     // half depth: 0.8 deep

    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(turn, 0, 1, 0);

    glColor3f(0.20f, 0.13f, 0.08f);                                   // legs
    drawBox(-hw,         0, -d,          -hw + 0.06f, 0.10f, -d + 0.06f);
    drawBox( hw - 0.06f, 0, -d,           hw,         0.10f, -d + 0.06f);
    drawBox(-hw,         0,  d - 0.06f,  -hw + 0.06f, 0.10f,  d);
    drawBox( hw - 0.06f, 0,  d - 0.06f,   hw,         0.10f,  d);

    glColor3f(0.78f, 0.70f, 0.58f);                                   // beige fabric
    drawBox(-hw, 0.10f, -d,  hw, 0.40f, d);                           // base
    drawBox(-hw, 0.40f, -d,  hw, 0.85f, -d + 0.18f);                  // back
    drawBox(-hw,         0.40f, -d,  -hw + 0.15f, 0.62f, d);          // left arm
    drawBox( hw - 0.15f, 0.40f, -d,   hw,         0.62f, d);          // right arm

    glColor3f(0.88f, 0.82f, 0.70f);                                   // seat cushion, lighter
    drawBox(-hw + 0.15f, 0.40f, -d + 0.18f,  hw - 0.15f, 0.48f, d);

    glColor3f(0.85f, 0.50f, 0.20f);                                   // orange pillows
    if (hw > 0.6f) {                                                  // sofa: one on each side
        drawBox(-hw + 0.17f, 0.48f, -d + 0.18f,  -hw + 0.50f, 0.78f, -d + 0.30f);
        drawBox( hw - 0.50f, 0.48f, -d + 0.18f,   hw - 0.17f, 0.78f, -d + 0.30f);
    } else {                                                          // armchair: one in the middle
        drawBox(-0.15f, 0.48f, -d + 0.18f,  0.15f, 0.76f, -d + 0.30f);
    }

    glPopMatrix();
}

/* ---------------------------------------------------------------------
 *  COFFEE TABLE: top + 4 legs, a white mug and a red book on it
 * ------------------------------------------------------------------- */
void drawCoffeeTable(float x, float z)
{
    float hw = 0.3f, hd = 0.5f;    // 0.6 x 1.0
    float h  = 0.45f;              // height

    glColor3f(0.50f, 0.32f, 0.16f);                                   // wood
    drawBox(x - hw, h - 0.05f, z - hd,  x + hw, h, z + hd);           // top
    drawBox(x - hw,         0, z - hd,         x - hw + 0.05f, h - 0.05f, z - hd + 0.05f);   // legs
    drawBox(x + hw - 0.05f, 0, z - hd,         x + hw,         h - 0.05f, z - hd + 0.05f);
    drawBox(x - hw,         0, z + hd - 0.05f, x - hw + 0.05f, h - 0.05f, z + hd);
    drawBox(x + hw - 0.05f, 0, z + hd - 0.05f, x + hw,         h - 0.05f, z + hd);

    glColor3f(0.95f, 0.95f, 0.92f);                                   // mug
    drawCylinder(x + 0.08f, h, z - 0.20f,  0.05f, 0.05f, 0.12f);

    glColor3f(0.60f, 0.15f, 0.12f);                                   // book
    drawBox(x - 0.15f, h, z + 0.05f,  x + 0.05f, h + 0.03f, z + 0.32f);
}
