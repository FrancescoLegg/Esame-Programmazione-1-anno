/*
 * gestionesudoku.h
 *
 *  Created on: May 16, 2025
 *      Author: Francesco Paolo Leggiero + Ilaria Buonamassa
 */

#ifndef GESTIONESUDOKU_H_
#define GESTIONESUDOKU_H_

#include "funzionidiaccesso.h"
#include "gestionematrici.h"


typedef enum{
	STATO_MENU,
	STATO_GIOCO,
	STATO_GIOCO_CARICATO,
    STATO_IMPOSTAZIONI,
	STATO_VITTORIA,
	STATO_USCITA
}StatoGioco;

int controllareNumeroInserito(griglia g, int r, int c, int valore);
void inizializzareGriglia(griglia *g);
void mescolareArrayNumeri(int numeri[]);
int inserireNellaCella(griglia *g, int riga, int colonna);
int riempireGriglia(griglia *g);
void svuotareCelle(griglia *g);
int verificareVittoria(griglia sudoku);
void setupPartita(griglia *sudoku);
int salvarePartita(griglia Sudoku);
griglia caricarePartita();
int gestioneGioco(griglia *sudoku);
int impostareDifficolta();


#endif /* GESTIONESUDOKU_H_ */
