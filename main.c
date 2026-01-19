#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int AskIntLimited(char msg[], int min, int max) {
    int val;

    printf("\n%s (compreso tra %d e %d)\n", msg, min, max);
    int success = scanf("%d", &val);
    fflush(stdin);
    if (val < min || val > max || success == 0) {
        printf("\nInput Invalido");
        return AskIntLimited(msg, min, max);
    }
    else
        return val;
}

int AskInt(char msg[]) {
    return AskIntLimited(msg, INT_MIN, INT_MAX);
}

int strLen (char * s) {
    int i = 0;
    while (s[i] != '\0') {
        i++;
    }
    return i;
}

char * AskValidString (char msg[]) {
    printf("\n%s\n", msg);

    // a quanto pare con gets se si preme solo invio, ritorna "\0" mentre con fgets "\n\0" - fgets sarebbe meglio perchè da dim max
    char str[100];
    gets(str);
    fflush(stdin);

    // oppure while ( getchar() != '\n' );

    if (str[0] == '\0') {
        printf("\nInvalida");
        return AskValidString(msg);
    }

    int len = strLen(str);
    char * ret = (char *) malloc(sizeof(char) * (len + 1));

    for (int i = 0; i<=len; i++) {
        ret[i] = str[i];
    }

    return ret;
}

void Es1 (int a, int b, int * quoziente, int * resto) {
    *quoziente = a/b;
    *resto = a % b;
}

void Es2 (int secondiTot, int * ore, int * minuti, int * secondi) {
    *secondi = secondiTot%60;
    *minuti = (secondiTot / 60) % 60;
    *ore = (secondiTot / 3600) % 24;
}

void Es3(int a, int b, int * ret1, int * ret2) {
    *ret1 = 1;
    for (int i = 0; i<b; i++) {
        *ret1 *= a;
    }

    *ret2 = 1;
    for (int i = 0; i<a; i++) {
        *ret2 *= b;
    }
}

void main4(void) {
    int n = AskIntLimited("Inserisci lunghezza array", 1, INT_MAX);
    int * array = (int * ) malloc (sizeof(int) * n);
    for (int i = 0; i<n; i++) {
        printf("\nInserisci elemento %d", i+1);
        array[i] = AskInt("");
    }

    printf("\nStampa:\n");
    for (int i = 0; i<n; i++) {
        printf("Elemento %d = %d\n", i+1, array[i]);
    }

    free(array);
    array = NULL;
}

int Es5(int **array, int len) {
    int move = 0;

    // compatta l'array
    for (int i = 0; i < len; i++) {
        if ((*array)[i] < 0) {
            move++;
        } else if (move > 0) {
            (*array)[i - move] = (*array)[i];
        }
    }

    int newLen = len - move;

    int *temp = realloc(*array, sizeof(int) * newLen);
    if (temp == NULL && newLen > 0) {
        printf("Errore realloc\n");
        exit(1);
    }

    *array = temp;
    return newLen;
}

struct Persona {
    char * Nome;
    char * Cognome;
    int Eta;
};

void main6(void) {
    struct Persona p;
    p.Nome = AskValidString("Nome");
    p.Cognome = AskValidString("Cognome");
    p.Eta = AskIntLimited("Eta", 0, 120);

    printf ("\nPersona con %d anni, di nome %s %s", p.Eta, p.Nome, p.Cognome);
}

struct Data {
    int giorno;
    int mese;
    int anno;
};

struct Data Es7_recente(struct Data d1, struct Data d2) {
    if (d1.anno * 365 + d1.mese * 30 + d1.giorno > d2.anno * 365 + d2.mese * 30 + d2.giorno)
        return d1;
    else
        return d2;
}

struct Persona_2 {
    char * Nome;
    int Eta;
};

void main8(void) {
    struct Persona_2 * p = (struct Persona * ) malloc(sizeof(struct Persona));
    (*p).Nome = AskValidString("Nome");
    (*p).Eta = AskIntLimited("Eta", 0, 120);

    printf ("\nPersona con %d anni, di nome %s %s", (*p).Eta, (*p).Nome);
    free(p);
    p = NULL;
}

struct Dipendente {
    char * Nome;
    int AnniServizio;
    float Stipendio;
};

void ImpostaDipendente(struct Dipendente * d, char * nome, int anni, float stipendio) {
    d->Nome = nome;
    d->AnniServizio = anni;
    d->Stipendio = stipendio;
}

struct Dipendente * AlmenoNAnni(struct Dipendente * from, int len, int anni, int * lenRet) {
    struct Dipendente * tutti = (struct Dipendente * ) malloc(sizeof(struct Dipendente) * len);

    int j=0;
    for (int i = 0; i<len; i++) {
        if (from[i].AnniServizio >= anni) {
            tutti[j] = from[i];
            j++;
        }
    }

    tutti = realloc(tutti, sizeof(struct Dipendente) * j);
    *lenRet = j;
    return tutti;
}

void main9(void) {
    struct Dipendente * dipendenti = (struct Dipendente * ) malloc(sizeof(struct Dipendente) * 3);
    ImpostaDipendente(&dipendenti[0], "Carlo", 5, 100);
    ImpostaDipendente(&dipendenti[1], "Chiara", 11, 100);
    ImpostaDipendente(&dipendenti[2], "Alberto", 4, 100);

    int lenOut;
    struct Dipendente * almeno10 = AlmenoNAnni(dipendenti, 3, 10, &lenOut);

    for (int i = 0; i<lenOut; i++){
        printf("\nDipendente: %s - Salario: %f - Anni servizio: %d", almeno10->Nome, almeno10->Stipendio, almeno10->AnniServizio);
    }

    free(dipendenti);
    dipendenti = NULL;
}

struct Libro {
    char * Titolo;
    int NumPag;
};

struct Libreria {
    struct Libro ** libri;
};

void AggiungiLibro (struct Libro *** libri, int * len, char * titolo, int numPag) {
    struct Libro ** libriTemp = realloc(*libri, sizeof(struct Libro * ) * (++(*len)) );

    if (libriTemp == NULL)
        exit(1);

    libriTemp[*len-1] = (struct Libro * ) malloc(sizeof(struct Libro));

    struct Libro * ultimo = *(libriTemp + *len -1);

    ultimo->NumPag = numPag;
    ultimo->Titolo = titolo;

    *libri = libriTemp;
}

void main10(void) {
    printf("\nLibreria vuota");
    struct Libreria libreria;
    int len = 0;
    libreria.libri = malloc(sizeof(struct Libro * ) * len);

    while (true) {
        AggiungiLibro(&libreria.libri, &len, AskValidString("Titolo"), AskIntLimited("Num pag", 1, INT_MAX));

        printf("\nLibreria: \n");
        for (int i = 0; i<len; i++) {
            printf("\nLibro %s - Pag: %d", libreria.libri[i]->Titolo, libreria.libri[i]->NumPag);
        }
        printf("\n");
    }

    free(libreria.libri);
}

int main(void) {
    printf("Inserisci numero esercizio\n");
    int es = AskIntLimited("Es: ", 1, 14);

    switch (es) {

        case 1: {
            int a = AskInt("Inserisci a");
            int b = AskIntLimited("Inserisci b (divisore)", 1, INT_MAX);
            int q, r;

            Es1(a, b, &q, &r);
            printf("Quoziente = %d, Resto = %d\n", q, r);
            break;
        }

        case 2: {
            int sec = AskIntLimited("Inserisci secondi totali", 0, INT_MAX);
            int h, m, s;

            Es2(sec, &h, &m, &s);
            printf("%d ore, %d minuti, %d secondi\n", h, m, s);
            break;
        }

        case 3: {
            int a = AskInt("Inserisci a");
            int b = AskInt("Inserisci b");
            int r1, r2;

            Es3(a, b, &r1, &r2);
            printf("%d^%d = %d\n", a, b, r1);
            printf("%d^%d = %d\n", b, a, r2);
            break;
        }

        case 4:
            main4();
            break;

        case 5: {
            int n = AskIntLimited("Lunghezza array", 1, INT_MAX);
            int *array = malloc(sizeof(int) * n);

            for (int i = 0; i < n; i++) {
                array[i] = AskInt("");
            }

            n = Es5(&array, n);

            printf("Array senza negativi:\n");
            for (int i = 0; i < n; i++) {
                printf("%d ", array[i]);
            }

            free(array);
            break;
        }

        case 6:
            main6();
            break;

        case 7: {
            struct Data d1, d2;

            d1.giorno = AskIntLimited("Giorno d1", 1, 31);
            d1.mese   = AskIntLimited("Mese d1", 1, 12);
            d1.anno   = AskInt("Anno d1");

            d2.giorno = AskIntLimited("Giorno d2", 1, 31);
            d2.mese   = AskIntLimited("Mese d2", 1, 12);
            d2.anno   = AskInt("Anno d2");

            struct Data recente = Es7_recente(d1, d2);
            printf("Data più recente: %d/%d/%d\n",
                   recente.giorno, recente.mese, recente.anno);
            break;
        }

        case 8:
            main8();
            break;

        case 9:
            main9();
            break;

        case 10:
            main10();
            break;

        case 11:
        case 12:
        case 13:
        case 14:
            printf("Esercizio %d non ancora implementato.\n", es);
            break;

        default:
            printf("Esercizio non valido.\n");
    }

    return 0;
}