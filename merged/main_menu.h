#ifndef MAIN_MENU_H_INCLUDED
#define MAIN_MENU_H_INCLUDED

typedef enum {
    mainMenu = 0,
    playing = 1,
    endScreen = 2
} gameState;

extern gameState state;
extern void drawMainMenu(void);
extern void displayMainMenu(void);
extern void menuMouse(int btn, int mouseState, int x, int y);
extern void passiveMouse(int x, int y);

#endif // MAIN_MENU_H_INCLUDED
