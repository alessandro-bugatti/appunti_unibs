#include <stdio.h>

//Esercizio 2
void bloyd(int N) {
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= i; ++j) {
            printf("%d ", i * j);
        }
        printf("\n");
    }
}

//Esercizio 3
void statistica(int voti[], int *voto_piu_comune, int *voto_meno_comune) {
    *voto_piu_comune = 18;
    *voto_meno_comune = 18;
    for (int i = 18; i <= 30; ++i) {
        if (voti[i] > voti[*voto_piu_comune]) {
            *voto_piu_comune = i;
        }
        if (voti[i] < voti[*voto_meno_comune]) {
            *voto_meno_comune = i;
        }
    }
}

//Esercizio 4
typedef struct
{
    int tipologia; //1- diritto, 2-rovescio, ecc.
    float vel;
    int tipo; // 1- vincente, 2 - gratuito
} Colpo;

typedef struct
{
    char nome[30];
    char cognome[30];
    float altezza;
    int destro; //1 - destro, 0 - mancino
    Colpo colpi[5000];
    int n_colpi;
} Giocatore;

//Suppongo che i tre parametri siano a zero
void vincenti_errori(Giocatore g, int *vincenti, int *gratuiti,
    int *forzati) {
    for (int i = 0; i < g.n_colpi; ++i) {
        if (g.colpi[i].tipo == 1) {
            *vincenti = *vincenti + 1;
        }
        //ecc. per gli altri due
    }
}

Giocatore tennista_migliore(Giocatore giocatori[], int n) {
    int v = 0, f = 0, g = 0, migliore = 0;
    float rapporto_migliore = 0;
    for (int i = 0; i < n; ++i) {
        vincenti_errori(giocatori[i], &v, &f, &g);
        if ((float)v / (f + g) > rapporto_migliore) {
            rapporto_migliore = (float)v / (f + g);
            migliore = i;
        }
    }
    return giocatori[migliore];
}

int main(void) {
    int voti[31] = {0};
    for (int i = 0; i < 31; ++i) {
        voti[i] = 0;
    }
    int n_voti, voto, piu_comune, meno_comune;
    printf("QUanti voti vuoi inserire: ");
    scanf("%d", &n_voti);
    for (int i = 0; i < n_voti; ++i) {
        printf("Inserisci il voto: ");
        scanf("%d", &voto);
        voti[voto]++;
    }
    statistica(voti, &piu_comune, &meno_comune);

    return 0;
}
