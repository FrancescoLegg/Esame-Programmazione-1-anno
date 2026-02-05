/*
 ============================================================================
 Name        : sudoku.c
 Author      : Francesco Leggiero
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

/* main.c */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <time.h>
#include "funzionidiaccesso.h"
#include "funzionimatematiche.h"
#include "gestionesudoku.h"
#include "variabiliglobali.h"
#include "gestionecursore.h"
#include "interfaccia.h"

int main() {
	griglia sudoku;

	eseguireSudoku(&sudoku);

    return 0;
}
