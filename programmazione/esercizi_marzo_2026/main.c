#include <stdio.h>
#include <string.h>
#define N 8

//Esercizio 2
int attacco(int m[][N]) {
    int r1, r2, c1, c2; //Posizione delle due regine
    int trovata = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (m[i][j] == 1 && trovata == 0) {
                r1 = i;
                c1 = j;
                trovata = 1;
            }
            else if (m[i][j] == 1) {
                r2 = i;
                c2 = j;
            }
        }
    }
    if (r1 == r2) {
        //Verifico che non ci sia nulla tra le due regine
        for (int i = c1 + 1; i < c2; ++i) {
            if (m[r1][i] != 0) {
                //C'è di mezzo almeno un pezzo
                return 0;
            }
        }
        return 1;
    }
    if (c1 == c2) {
        for (int i = r1 + 1; i < r2; ++i) {
            if (m[i][c1] != 0) {
                return 0;
            }
        }
        return 1;
    }
    //Per le diagonali ci si sposterebbe in modo analogo
}

#define MAX 101

//Esercizio 3
int verifica(char V1[], char V2[]) {
    int conta = 0;
    int len = strlen(V1);
    int j = len - 1;
    for (int i = 0; V1[i] != '\0'; i++) {
        if (V1[i] != V2[j]) {
            conta++;
        }
        j--;
    }
    return conta;
}

//Esercizio 4

typedef struct
{
    char titolo[MAX];
    char autore[MAX];
    char tipologia[MAX];
} Opera;

typedef struct
{
    char titolo[MAX];
    char data_inizio[MAX];
    char data_fine[MAX];
    Opera opere[MAX];
    int n_opere;
} Mostra;

int quante_opere(Mostra M, char A[], char T[]) {
    int conta = 0;
    for (int i = 0; i < M.n_opere; i++) {
        if (strncmp(M.opere[i].autore, A, MAX) == 0 &&
            strncmp(M.opere[i].tipologia, T, MAX)== 0 ) {
            conta++;
        }
    }
    return conta;
}

void sposta_opere(Mostra *M1, Mostra *M2, char A[]) {
    //scorre tutte le opere di M1
    for (int i = 0; i < M1->n_opere; ++i) {
        if (strncmp(M1->opere[i].autore, A, MAX) == 0) {
            //Sposto l'opera da M1 a M2
            M2->opere[M2->n_opere] = M1->opere[i];
            M2->n_opere++;
            //Elimino l'opera spostata da M1
            for (int j = i; j < M1->n_opere - 1; j++) {
                M1->opere[j] = M1->opere[j + 1];
            }
            M1->n_opere--;
            i--;
        }
    }
}

int main(void) {
    char V1[MAX], V2[MAX];
    printf("Inserisci il primo virus: ");
    scanf("%s", V1);
    int len = strlen(V1);
    printf("Inserisci il secondo virus, deve avere lunghezza %d: ", len);
    scanf("%s", V2);
    while (strlen(V2) != len) {
        printf("Attenzione, la lunghezza non è corretta, deve essere %d, reinserisci: ", len);
        scanf("%s", V2);
    }
    int errori = verifica(V1, V2);
    if (errori == 0) {
        printf("I due virus sono retrocompatibili\n");
    }
    else {
        printf("Ci sono %d basi che non corrispondono\n", errori);
    }
    return 0;
}
