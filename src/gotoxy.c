/*
 * gotoxy.c
 *
 *  Created on: May 23, 2025
 *      Author: Utente
 */

#include <windows.h>

void gotoxy(int x, int y) {
    COORD coord = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

