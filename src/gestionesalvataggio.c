/*
 * salvataggio.c
 *
 *  Created on: 25 giu 2025
 *      Author: ilaria
 */
#include "gestionesalvataggio.h"

#include <stdio.h>
#include <stdlib.h>
#include "funzionidiaccesso.h"
#include "variabiliglobali.h"
#include "gestionematrici.h"
#include "gotoxy.h"
#include "funzionimatematiche.h"
#include "interfaccia.h"
#include "costanti.h"

// Funzione per salvare la partita su un file
int salvarePartita(griglia sudoku){
    FILE *filedisalvataggio; // file in cui saranno salvate le informazioni
    int i; //indicatore per le righe
    int j; //indicatore per le colonna
    int risultato; // variabile booleana vero=sucesso falso=errore

    risultato=FALSO;
    //apertura del file in modalità scrittura
    filedisalvataggio = fopen("salvataggi/partita.txt", "w");

    if (filedisalvataggio != NULL) {
    	//Salva prima la dimensione della griglia
    	fprintf(filedisalvataggio, "%d\n", leggereDimensioneGriglia(sudoku));
    	i=0;
    	while(i<leggereDimensioneGriglia(sudoku)){
    		j=0;
    		while(j<leggereDimensioneGriglia(sudoku)){
    			fprintf(filedisalvataggio, "%d ", leggereValoreGriglia(sudoku, i, j));
    			j=j+1;
    		}
    		fprintf(filedisalvataggio, "\n"); // Viene aggiunta una  newline alla fine di ogni riga
    		i=i+1;
    	}
    	fclose(filedisalvataggio);
    	risultato=VERO;
    } else {
    	printf("Errore nell'apertura del file di salvataggio.\n");
    }
    return risultato;
}

griglia caricarePartita(){
    FILE *filedisalvataggio;
    griglia sudoku;
    int i;
    int j;
    int tmp;
    int controllo;
    int dimensione;

    controllo = VERO;

    // Apertura file
   	filedisalvataggio = fopen("salvataggi/partita.txt", "r");

    if (filedisalvataggio != NULL) {
        // Legge la dimensione
        if (fscanf(filedisalvataggio, "%d", &dimensione) == 1) {
        	dimensioneGriglia = dimensione;
            scrivereDimensioneGriglia(&sudoku, dimensione);
            allocaSpazio(&sudoku, dimensione);

            // Aggiorna variabili globali
            dimensioneGriglia = dimensione;
            dimensioneSottogriglia = calcolareDimensioneSottogriglia(dimensione);

            i = 0;
            while (i < dimensione && controllo == VERO) {
                j = 0;
                while (j < dimensione && controllo == VERO) {
                    if (fscanf(filedisalvataggio, "%d", &tmp) == 1) {
                        scrivereValoreGriglia(&sudoku, i, j, tmp);
                    } else {
                        printf("Errore nella lettura del file.\n");
                        controllo = FALSO;
                    }
                    j = j + 1;
                }
                i = i + 1;
            }
        } else {
            printf("Errore nella lettura della dimensione.\n");
            controllo = FALSO;

        }

        fclose(filedisalvataggio);

        if (controllo == VERO) {
            system("cls");
            stampareGioco(sudoku);
        }
    } else {
    	system("cls");
    	gotoxy((80 - 48) / 2, 12);
        printf("Nessun file di salvataggio presente da caricare.\n");
        controllo = FALSO;

    }
    if (controllo == FALSO){
    	scrivereDimensioneGriglia(&sudoku, 0); // forza dimensione a 0 per riconoscere errore
    }

    return sudoku;
}
