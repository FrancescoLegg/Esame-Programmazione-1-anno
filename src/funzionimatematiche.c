 /*
 * funzionimatematiche.c
 *
 *  Created on: May 16, 2025
 *      Author: Francesco Pio Capurso
 */
#include "funzionimatematiche.h"
#include <math.h>
#include "costanti.h"

//funzione che si occupa di calcolare il modulo tra due numeri
int calcolareModulo(int a, int b){
	int q;
	int r;
	int modulo;
	if(b != FALSO){
		q = a/b;
		r = a-q*b;
		modulo = r;
	}
	else{
		modulo = ERRORE;
	}
	return modulo;
}

//funzione che utilizza la radice della dimensioneGriglia per ricavare la grandezza della sottogriglia
int calcolareDimensioneSottogriglia(int dimensioneGriglia) {
	int trovato;
	int valore;
	int sottogriglia;

	valore=1;
	trovato = FALSO;
	sottogriglia=0;
	while(trovato == FALSO && valore <= dimensioneGriglia){
		if(valore*valore == dimensioneGriglia){
			sottogriglia = valore;
			trovato = VERO;
		}
	valore = valore + 1;
	}
	return sottogriglia;
}
