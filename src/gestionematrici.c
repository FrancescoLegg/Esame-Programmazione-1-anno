/*
 * gestionematrici.c
 *
 *  Created on: Jun 15, 2025
 *      Author: Francesco Paolo Leggiero
 */
#include <stdlib.h>
#include "funzionidiaccesso.h"


void allocaSpazio(griglia *g, int dim) {
	int i;
	i = 0;

	g->valore = (int **)malloc(dim * sizeof(int *));
	while (i < dim) {
		*(g->valore + i) = (int *)malloc(dim * sizeof(int));
		i = i + 1;
	}
	return;
	}
void deallocaSpazio(griglia *g) {
	int i;
	i = 0;
	while (i < leggereDimensioneGriglia(*g)) {
		free(*(g->valore + i));
		i = i + 1;
	}
	free(g->valore);
}


