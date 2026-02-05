/*
 * funzionidiaccesso.h
 *
 *  Created on: May 16, 2025
 *      Author: Jacopo Rocco Colasuonno
 */

#ifndef FUNZIONIDIACCESSO_H_
#define FUNZIONIDIACCESSO_H_

typedef struct{
	int dimensione;
	int **valore;
}griglia;

//-----------------------Griglia-------------------------------------
int leggereValoreGriglia(griglia g, int r, int c);
void scrivereValoreGriglia(griglia *g, int r, int c, int valore);
int leggereDimensioneGriglia(griglia g);
void scrivereDimensioneGriglia(griglia *g, int dimensione);
//-------------------------------------------------------------------

#endif /* FUNZIONIDIACCESSO_H_ */
