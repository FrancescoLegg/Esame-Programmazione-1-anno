/*
 * gestionecursore.c
 *
 *  Created on: Jun 17, 2025
 *      Author: Francesco Pio Capurso
 */
#include <windows.h>

//funzioni messe a disposizione da windows.h per nascondere e mostrare il cursore a schermo
void nascondereCursore() {
    HANDLE consoleHandle;
    CONSOLE_CURSOR_INFO cursoreInfo;

    consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleCursorInfo(consoleHandle, &cursoreInfo);
    cursoreInfo.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &cursoreInfo);
}

void mostrareCursore() {
    HANDLE consoleHandle;
    CONSOLE_CURSOR_INFO cursoreInfo;

    consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleCursorInfo(consoleHandle, &cursoreInfo);
    cursoreInfo.bVisible = TRUE;
    SetConsoleCursorInfo(consoleHandle, &cursoreInfo);
}
