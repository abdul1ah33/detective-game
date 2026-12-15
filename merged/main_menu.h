#ifndef MAIN_MENU_H_INCLUDED
#define MAIN_MENU_H_INCLUDED

typedef enum {
    mainMenu = 0,
    playing = 1,
    endScreen = 2
} gameState;

extern gameState state;
extern void drawMainMenu(void);

#endif // MAIN_MENU_H_INCLUDED
