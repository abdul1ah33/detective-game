#ifndef END_SCREEN_H
#define END_SCREEN_H

/*
 * end_screen.h - the 2D screen shown when the game is finished.
 *
 * Call it at the END of display(), after everything else, when the game is over:
 *     if (gameOver) drawEndScreen();
 * It covers the whole window, so the 3D scene behind it doesn't show.
 */
void drawEndScreen();

#endif
