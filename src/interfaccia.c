/*
 * interfaccia.c
 *
 *  Created on: May 16, 2025
 *      Author: Stefano Gemma
 */
#include "interfaccia.h"

#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <time.h>
#include "gotoxy.h"
#include "funzionimatematiche.h"
#include "funzionidiaccesso.h"
#include "variabiliglobali.h"
#include "gestionecursore.h"
#include "gestionesalvataggio.h"

// Funzione per stampare i numeri delle colonne in alto
void stampareNumeriColonne() {
    int j;
    int riquadro;

    riquadro = calcolareDimensioneSottogriglia(dimensioneGriglia);

    printf("    "); // Spazio per allineamento con numeri di riga // Spazio per allineamento con numeri di riga
    j = 0;
    while (j < dimensioneGriglia) {
        if (calcolareModulo(j, riquadro) == 0)
            printf(" "); // Allinea con il '|' verticale
        	printf(" %2d ", j + 1); // Numero colonna centrato
        j = j + 1;
    }
    printf("\n");
}

// Funzione per stampare una linea orizzontale di separazione
void stampareLineaOrizzontale() {
    int j;
    int riquadro;

    riquadro = calcolareDimensioneSottogriglia(dimensioneGriglia);

    printf("    "); // Allineamento con numeri di riga
    j = 0;
    while (j < dimensioneGriglia) {
        if (calcolareModulo(j, riquadro) == 0)
            printf("+");
        	printf("----");
        j = j + 1;
    }
    printf("+\n");
}

// Funzione per stampare una singola riga di dati
void stampareRigaDati(griglia g, int i) {
    int j;
    int val;
    int riquadro;

    riquadro = calcolareDimensioneSottogriglia(dimensioneGriglia);

    printf(" %2d ", i + 1); // Stampa numero della riga

    j = 0;
    while (j < dimensioneGriglia) {
        if (calcolareModulo(j, riquadro) == 0)
            printf("|");
        val = leggereValoreGriglia(g, i, j);
        if (val == 0)
        	printf("  . ");
        else
            printf(" %2d ", val); // Spazio per due cifre
        j = j + 1;
    }
    printf("|\n");
}

//Semplice funzione che si occupa di formattare la stampa della griglia
void stampareGriglia(griglia g) {
  int i;
  int riquadro;

  riquadro = calcolareDimensioneSottogriglia(dimensioneGriglia);

  // Stampa i numeri delle colonne
  stampareNumeriColonne();

  i = 0;
  while (i < dimensioneGriglia) {
	// Stampa linea orizzontale quando necessario
    if (calcolareModulo(i, riquadro) == 0) {
    	stampareLineaOrizzontale();
    }
    // Stampa la riga di dati
    stampareRigaDati(g, i);

    i = i + 1;
  }

  stampareLineaOrizzontale();
  return ;
}



void stampareMenuIniziale(){
	//Titolo
    gotoxy((80-6)/2, 0);
    printf("Sudoku");

    //New Game
    gotoxy((80-8)/2, 6);
    printf("Nuovo[N]");

    //Carica Partita
    gotoxy((80-17)/2, 8);
    printf("Carica Partita[C]");

    gotoxy((80-7)/2, 10);
    printf("Esci[E]");

    return ;
}

//Funzione che viene richiamata quando l'utente inzia una partita, si occupa di creare l'interfaccia.
void stampareGioco(griglia sudoku){

	if(dimensioneGriglia <= 9){ //anche qui distinguiamo quando il sudoku è più piccolo o uguale a 9 per gestire gli spazi dell'interfaccia
		gotoxy(0, (25-14)/2);
		stampareGriglia(sudoku);
		int i;
		i=0;
		while(i<24){
			gotoxy(50, i);
			printf("|");
			i=i+1;
		}


		gotoxy(50 + ((30 - 11) / 2), 0);
		printf("Salvatggi:");
		gotoxy(53, 2);
		printf("I salvataggi sono");
		gotoxy(53, 3);
		printf("automatici, e verra'");
		gotoxy(53, 4);
		printf("caricato l'ultimo sudoku");
		gotoxy(53, 5);
		printf("con l'ultima mossa fatta");
		gotoxy(53, 6);
		printf("se dal menu si sceglie");
		gotoxy(53, 7);
		printf("caricare partita.");

		i=0;
		while(i<(80-50)-1){
			gotoxy(50+1+i, 10);
			printf("-");
			i=i+1;
		}

		gotoxy(50+(30-12)/2, 12);
		printf("Inserimento:");

		gotoxy(50+(30-6)/2, 14);
		printf("Riga: ");
		gotoxy(50+(30-9)/2, 15);
		printf("Colonna: ");
		gotoxy(50+(30-8)/2, 16);
		printf("Valore: ");

		gotoxy(52+(30-29)/2, 22);
		printf("digitare 99 nel campo righe");
		gotoxy(52+(30-29)/2, 23);
		printf("per tornare al menu.");
	}
	else if(dimensioneGriglia >9){ //interfaccia diverse se il sudoku è 16x16
		gotoxy(0, (25-22)/2);
		stampareGriglia(sudoku);
		int i;
		i=0;
		while(i<24){
			gotoxy(73, i);
			printf("|");
			i=i+1;
		}
		gotoxy(74, 10);
		printf("Rig: ");
		gotoxy(74, 12);
		printf("Col: ");
		gotoxy(74, 14);
		printf("Val: ");

		gotoxy(10, 23);
		printf("digitare 99 nel campo righe per tornare al menu");
	}

	return;
}

void menuImpostazioni(){ // DA RIVEDERE
	char scelta;
	int risultato;
	int c;

	system("cls");
	nascondereCursore();

	gotoxy((80-12)/2,0);
	printf("Impostazioni");

	gotoxy((80-53)/2,4);
	printf("*valori validi per l'impostazione difficolta: 0, 1, 2");

	gotoxy((80-54)/2,5);
	printf("*valori validi per l'impostazione dimensione: 4, 9, 16");

	gotoxy((80-13)/2,10);
	printf("difficolta: %d", difficolta);

	gotoxy((80-13)/2,12);
	printf("dimensione: %d ", dimensioneGriglia);


	gotoxy((80-20)/2, 23);
	printf("Cambia[C] Prosegui[P]");

	scelta=getch();
	mostrareCursore();
	if(scelta == 'C' || scelta == 'c'){
		gotoxy((80-13)/2,10);
		printf("difficolta:  ");
		risultato = scanf("%d", &difficolta);
		if(risultato != 1) {// Pulisce l'input del buffer
			while ((c = getchar()) != '\n' && c != EOF);
			difficolta = 0; // Inposta il valore di default
				}
		if(difficolta != 0 && difficolta != 1 && difficolta != 2){
			nascondereCursore();
			difficolta = 0;
			gotoxy((80-32)/2, 19);
			printf("Inserire valore valido (0, 1, 2)");
			Sleep(3000);
			menuImpostazioni();
		}
		gotoxy((80-13)/2 ,12);
		printf("dimensione:  ");
		risultato = scanf("%d", &dimensioneGriglia);
		if(risultato != 1) {// Pulisce l'input del buffer
				while ((c = getchar()) != '\n' && c != EOF);
				dimensioneGriglia = 9; // Inposta il valore di default
						}
		if(dimensioneGriglia != 4 && dimensioneGriglia != 9 && dimensioneGriglia != 16){
			nascondereCursore();
			dimensioneGriglia=9;
			gotoxy((80-32)/2, 19);
			printf("Inserire valore valido (4, 9, 16)");
			Sleep(3000);
			menuImpostazioni();
		}

		menuImpostazioni();
	}
	else if(scelta == 'P' || scelta == 'p'){
		if(difficolta >= 0 && difficolta <=2){
			if(dimensioneGriglia == 4 || dimensioneGriglia == 9 || dimensioneGriglia == 16)
		//stampareMenuIniziale();
				nascondereCursore();
		}
		else {
			gotoxy((80-32)/2, 19);
			printf("Inserire valori validi");
		}
	}
	else{									//caso in cui la scelta inserita dall'utene non sia valida
		nascondereCursore();
	    gotoxy((80-25)/2, 19);
	    printf("Scelta non valida! Premere C o P");
	    Sleep(2000);
	    menuImpostazioni();
	}

	nascondereCursore();

	return ;
}

void menuVittoria(){
	system("cls");
	gotoxy((80-10)/2,10);
	printf("Hai vinto!");
	return ;
}
