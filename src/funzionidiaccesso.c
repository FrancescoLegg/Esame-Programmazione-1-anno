/*
 * funzionidiaccesso.c
 *
 *  Created on: May 16, 2025
 *      Author: Jacopo Rocco Colasuonno
 */

#include "funzionidiaccesso.h"

//-----------------------Griglia-------------------------------------
int leggereValoreGriglia(griglia g, int r, int c) {
  int v;
  v = *(*(g.valore + r) + c);
  return v;
}

void scrivereValoreGriglia(griglia *g, int r, int c, int valore) {
  *(*(g->valore + r) + c) = valore;
  return;
}

int leggereDimensioneGriglia(griglia g){
	int d;
	d = g.dimensione;
	return d;
}

void scrivereDimensioneGriglia(griglia *g, int dimensione){
	g->dimensione = dimensione;
	return ;
}

//------------------------------------------------------------------
