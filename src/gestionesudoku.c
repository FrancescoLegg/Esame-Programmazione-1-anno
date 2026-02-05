/*
 * gestionesudoku.c
 *
 *  Created on: May 16, 2025
 *      Author: Francesco Paolo Leggiero + Ilaria Buonamassa
 */
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include "funzionidiaccesso.h"
#include "funzionimatematiche.h"
#include "gotoxy.h"
#include "variabiliglobali.h"
#include "gestionematrici.h"
#include "gestionecursore.h"
#include "interfaccia.h"
#include "gestionesudoku.h"
#include "costanti.h"
#include "gestionesalvataggio.h"
#include "costanti.h"


//Funzione che si occupa di calcolare il numro di celle che saranno vuote in base alla difficoltà
int impostareDifficolta(){
    int numeriTotaliSudoku = dimensioneGriglia*dimensioneGriglia;
    int celleVuote;

    celleVuote = 0;
    if(difficolta == FACILE)
    	celleVuote = (numeriTotaliSudoku * 23)/100;
    else if(difficolta == MEDIO)
    	celleVuote = (numeriTotaliSudoku * 34)/100;
    else if(difficolta == DIFFICILE)
    	celleVuote = (numeriTotaliSudoku * 45)/100;


    return celleVuote;
}

//Funzione che si occupa di controllare se il numero inserito dall'utente, nella casella vuota, è valido o meno
int controllareNumeroInserito(griglia g, int r, int c, int valore) {
	int valoreValido;
	int colonnaInizialeSottogriglia;
	int rigaInizialeSottogriglia;
	int j;
	int i;

	valoreValido= VERO; // Valore valido
	i = 0;
	while (i < dimensioneGriglia) {
		if (leggereValoreGriglia(g, r, i) == valore || leggereValoreGriglia(g, i, c) == valore)
				valoreValido = 0; // Valore non valido
		i = i + 1;
	}

	rigaInizialeSottogriglia = r - calcolareModulo(r, dimensioneSottogriglia); //Serve per calcolare in quale sottogriglia siamo così da poterla analizzare
	colonnaInizialeSottogriglia = c - calcolareModulo(c, dimensioneSottogriglia); //Serve per calcolare in quale sottogriglia siamo così da poterla analizzare

	//Ciclo che si occupa di controllare tutta la sottogriglia
	i = 0;
	while (i < dimensioneSottogriglia) {
		j = 0;
		while (j < dimensioneSottogriglia) {
			if (leggereValoreGriglia(g, rigaInizialeSottogriglia + i, colonnaInizialeSottogriglia + j) == valore)
				valoreValido = FALSO; // valore non valido
			j = j + 1;
		}
		i = i + 1;
	}
  return valoreValido;
}

//Inizializza tutta la griglia a 0
void inizializzareGriglia(griglia *g){
	int i;
	int j;

	i = 0;
	while (i < dimensioneGriglia) {
		j = 0;
		while (j < dimensioneGriglia) {
			scrivereValoreGriglia(g, i, j, 0);
			j = j + 1;
		}
		i = i + 1;
	}

	return;
}


// Funzione per inizializzare e mescolare l'array di numeri
void mescolareArrayNumeri(int numeri[]) {
    int i;
    int j;
    int temp;

    // Inizializza l'array con valori da 1 a dimensioneGriglia
    i = 0;
    while (i < dimensioneGriglia) {
        numeri[i] = i + 1;
        i = i + 1;
    }

    // Mescola l'array dei numeri in modo casuale
    i = dimensioneGriglia - 1;
    while (i > 0) {
        j = rand() % (i + 1);
        temp = numeri[i];
        numeri[i] = numeri[j];
        numeri[j] = temp;
        i = i - 1;
    }
}

// Funzione che inserire numeri in una cella vuota
int inserireNellaCella(griglia *griglia, int riga, int colonna) {
    int numeri[16];
    int i;
    int successo;

    // Prepara l'array dei numeri mescolati
    mescolareArrayNumeri(numeri);

    i = 0;
    successo = FALSO; // viene inpostato a falso nel caso il riempimento fallisce

    while (i < dimensioneGriglia && successo == FALSO) {
        // Controllo se il numero può essere inserito secondo le regole del Sudoku
        if (controllareNumeroInserito(*griglia, riga, colonna, numeri[i])) {
            // Inserisco il numero nella cella
            scrivereValoreGriglia(griglia, riga, colonna, numeri[i]);

            // Chiamo ricorsivamente la funzione principale per riempire la prossima cella
            if (riempireGriglia(griglia)) {
                successo = VERO; // Se ha successo, segno che tutto va bene
            } else {
                scrivereValoreGriglia(griglia, riga, colonna, 0);
            }
        }
        i = i + 1;
    }

    return successo;
}

// Funzione principale semplificata
int riempireGriglia(griglia *g) {
    int riga;
    int colonna;
    int variabileDiControllo; // Variabile per capire se il riempimento è andato a buon fine

    riga = 0;
    variabileDiControllo = VERO;

    while (riga < dimensioneGriglia && variabileDiControllo == VERO) {
        colonna = 0;
        while (colonna < dimensioneGriglia && variabileDiControllo == VERO) {
            // Se la cella è vuota (valore 0), provo a riempirla
            if (leggereValoreGriglia(*g, riga, colonna) == 0) {
                variabileDiControllo = inserireNellaCella(g, riga, colonna);
            }
            colonna = colonna + 1;
        }
        riga = riga + 1;
    }

    // Ritorna VERO(1) se la griglia è stata riempita correttamente, FALSO(0) altrimenti
    return variabileDiControllo;
}
// funzione che in base alla difficoltà rimuova casualmente i valori dalle celle
void svuotareCelle(griglia *g){
	int contatore;
	int righe;
	int colonna;

	contatore = 0;
	while(contatore < impostareDifficolta(difficolta)){
		righe = calcolareModulo(rand(), dimensioneGriglia);
		colonna = calcolareModulo(rand(), dimensioneGriglia);
		if(leggereValoreGriglia(*g, righe, colonna) != 0){
			scrivereValoreGriglia(g, righe, colonna, 0);
			contatore = contatore+1;
		}
	}
	return ;
}

//Controlla l'intera griglia e se non ci sono più 0 ritorna vittoria = 1,
//essendo che ad ogni inserimento controlliamo se il numero inserito è valido, basta sapere che la griglia è completamente piena per sapere se
//l'utente ha finito il sudoku oppure no
int verificareVittoria(griglia sudoku){
	int i;
	int j;
	int vittoria;

	i = 0;
	vittoria = VERO;
	while(i < dimensioneGriglia){
		j = 0;
		while(j < dimensioneGriglia){
			if(leggereValoreGriglia(sudoku, i, j) == 0){
				vittoria = FALSO;
			}
			j = j+1;
		}
		i=i+1;
	}
	return vittoria;
}

//semplice funzione per fare il setup delle varie dimensionini e dei cambi di griglia
void setupPartita(griglia *sudoku){
	system("cls");
	system("cls");
	dimensioneSottogriglia = calcolareDimensioneSottogriglia(dimensioneGriglia);
	scrivereDimensioneGriglia(sudoku, dimensioneGriglia);
	allocaSpazio(sudoku, dimensioneGriglia);
    inizializzareGriglia(sudoku);
    riempireGriglia(sudoku);
    svuotareCelle(sudoku);
    stampareGioco(*sudoku);

    return ;
}



int leggiInteroOEsci(int valore) {
    char tasto;
    tasto = getch();
    if (tasto == 'm' || tasto == 'M')
    	stampareMenuIniziale();
    ungetc(tasto, stdin);
    scanf("%d", &valore);
    return 1;
}

int verificareNumero(int valore){
	int i;
	int numeri[dimensioneGriglia];
	int trovato; //booleano

	trovato=FALSO;
	 i = 0;
	   while (i < dimensioneGriglia) {
	        numeri[i] = i + 1;
	        i = i + 1;
	    }
	   i=0;
	    while(i<dimensioneGriglia && trovato == FALSO){
	    	if(valore == numeri[i]){
	    		trovato=VERO;
	    	}
	    }
	   return trovato;
}
//Funzione che gestisce gli input mentre l'untente è in partita
int gestioneGioco(griglia *sudoku){
	int riga;
	int colonna;
	int valore;
	int valoreMassimo;
	int erroreInput;
	int controlloStato;

	controlloStato = 1;
	erroreInput = 0;
	riga = 0;
	colonna = 0;
	valore = 0;

	while(verificareVittoria(*sudoku) != 1 && controlloStato != 2){
			erroreInput = 0;
			salvarePartita(*sudoku);

			//Se la dimensione è minore o uguale a 9, non ci sono problemi di spazi quindi va usata un'interfaccia classica
			if(dimensioneGriglia <= 9){
				valoreMassimo = 9;

				gotoxy((50-25)/2, 21);
				printf("                          ");

				mostrareCursore();
				gotoxy(69, 14);
				scanf("%d", &riga);
				if(riga == 99){
					controlloStato = 2; //quando a questa varibile assegnamo valore 2, il resto del codice non viene eseguito e nel main il gioco passa allo stato STATO_MENU
				}else{
					//Altrimenti continua con gli iserimenti e le veriche
					gotoxy(69, 15);
					scanf("%d", &colonna);
					gotoxy(69, 16);
					scanf("%d", &valore);
					nascondereCursore();

					if (riga < 1 || riga > valoreMassimo || colonna < 1 || colonna > valoreMassimo || valore < 1 || valore > valoreMassimo) {
						erroreInput = 1;
					} else if (controllareNumeroInserito(*sudoku, riga-1, colonna-1, valore) == 0) {
						erroreInput = 1;
					} else {
						scrivereValoreGriglia(sudoku, riga-1, colonna-1, valore);
					}

					if (erroreInput == 1) {
						gotoxy((50-25)/2, 21);
						printf("Valore inserito non valido");
						Sleep(2000);
					}

					gotoxy(69, 14); printf("  ");
					gotoxy(69, 15); printf("  ");
					gotoxy(69, 16); printf("  ");

					gotoxy(0, (25-14)/2);
					stampareGriglia(*sudoku);
				}
			}

			//Questa parte di codice è analoga alla precedente, però si occupa di creare un'interfaccia molto più semplice a causa della dimensione
			//ingombrante della griglia 16x16
			else if(dimensioneGriglia > 9){
				valoreMassimo = 16;

				gotoxy((72-25)/2, 24);
				printf("                          ");

				mostrareCursore();
				gotoxy(78, 10);
				scanf("%d", &riga);
				if(riga == 99){
					controlloStato = 2;
				}else{

					gotoxy(78, 12);
					scanf("%d", &colonna);
					gotoxy(78, 14);
					scanf("%d", &valore);
					nascondereCursore();

					if (riga < 1 || riga > valoreMassimo || colonna < 1 || colonna > valoreMassimo || valore < 1 || valore > valoreMassimo) {
						erroreInput = 1;
					} else if (controllareNumeroInserito(*sudoku, riga-1, colonna-1, valore) == 0) {
						erroreInput = 1;
					} else {
						scrivereValoreGriglia(sudoku, riga-1, colonna-1, valore);
						salvarePartita(*sudoku);
					}

					if (erroreInput == 1) {
						gotoxy((72-25)/2, 24);
						printf("Valore inserito non valido");
						Sleep(2000);
					}

					gotoxy(78, 10); printf("  ");
					gotoxy(78, 12); printf("  ");
					gotoxy(78, 14); printf("  ");

					gotoxy(0, (25-22)/2);
					stampareGriglia(*sudoku);
				}
			}
		}

		nascondereCursore();

		return controlloStato;
	}
