#include <cstdlib>
#include "textures.h"

GLuint wallpaperTexture = 0;

/*
 * How the diamond pattern works
 * -----------------------------
 * The image is 64 x 64 pixels, split into 4 tiles of 32 x 32.
 * Inside one tile, (u, v) is the pixel position, and (16, 16) is the centre.
 *
 *     d = |u - 16| + |v - 16|
 *
 * d is the "walking distance" from the centre (only moving left/right/up/down).
 * All pixels with the same d form a DIAMOND around the centre:
 *
 *        d = 2          . . 2 . .
 *                       . 2 1 2 .
 *                       2 1 0 1 2
 *                       . 2 1 2 .
 *                       . . 2 . .
 *
 * So:   d < 6        -> inside the diamond  (lighter burgundy)
 *       d == 7 or 8  -> a ring around it    (gold outline)
 *       u == 0 or 1  -> a thin vertical line at the tile edge (gold stripe)
 *       anything else-> background burgundy
 */
static void makeWallpaper()
{
    const int SIZE = 64;                       // must be a power of 2 (64, 128, 256...)
    static unsigned char pixels[SIZE][SIZE][3];   // [row][column][red, green, blue]

    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            int u = x % 32;                    // position inside the 32x32 tile
            int v = y % 32;
            int d = abs(u - 16) + abs(v - 16);

            // background burgundy
            unsigned char r = 95, g = 28, b = 38;

            if (d < 6)            { r = 125; g = 42;  b = 52; }  // diamond fill
            if (d == 7 || d == 8) { r = 175; g = 140; b = 70; }  // gold outline
            if (u == 0 || u == 1) { r = 150; g = 115; b = 55; }  // gold stripe

            pixels[y][x][0] = r;
            pixels[y][x][1] = g;
            pixels[y][x][2] = b;
        }
    }

    // 1) ask OpenGL for a new texture "ticket" number
    glGenTextures(1, &wallpaperTexture);

    // 2) make it the current texture, so the next calls affect it
    glBindTexture(GL_TEXTURE_2D, wallpaperTexture);

    // 3) REPEAT = when texture coordinates go past 1, start the image again
    //    (that's what makes it tile across a long wall)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // 4) smoothing when the texture is drawn bigger / smaller than its real size
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    // 5) upload the pixels. gluBuild2DMipmaps also makes smaller copies
    //    (mipmaps) so far-away walls don't flicker.
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, SIZE, SIZE,
                      GL_RGB, GL_UNSIGNED_BYTE, pixels);
}

void loadTextures()
{
    makeWallpaper();
}
