/*
 * interfaccia.h
 *
 *  Created on: May 16, 2025
 *      Author: Stefano Gemma
 */

#ifndef INTERFACCIA_H_
#define INTERFACCIA_H_

#include "gotoxy.h"
#include "funzionidiaccesso.h"

void stampareNumeriColonne();
void stampareLineaOrizzontale();
void stampareRigaDati(griglia g, int numeroRiga);
void stampareGriglia(griglia g);
void stampareMenuIniziale();
void stampareGioco(griglia sudoku);
void menuImpostazioni();
void menuVittoria();
void menuSalvataggio(griglia sudoku);
griglia menuCaricamento(int scelta);

#endif /* INTERFACCIA_H_ */
