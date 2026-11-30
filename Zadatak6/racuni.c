#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "racuni.h"

PozicijaArtikl stvoriArtikl(const char* naziv, int kolicina, double cijena) {
    PozicijaArtikl novi = (PozicijaArtikl)malloc(sizeof(Artikl));
    if (!novi) {
        printf("Greska pri alokaciji memorije za artikl!\n");
        return NULL;
    }
    snprintf(novi->naziv, MAX_SIZE, "%s", naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->next = NULL;
    return novi;
}

PozicijaRacun stvoriRacun(Datum d) {
    PozicijaRacun novi = (PozicijaRacun)malloc(sizeof(Racun));
    if (!novi) {
        printf("Greska pri alokaciji memorije za racun!\n");
        return NULL;
    }
    novi->datum = d;

    novi->glavaArtikla = (PozicijaArtikl)malloc(sizeof(Artikl));
    if (!novi->glavaArtikla) {
        printf("Greska pri alokaciji memorije za glavu artikala!\n");
        free(novi);
        return NULL;
    }
    novi->glavaArtikla->next = NULL;

    novi->next = NULL;
    return novi;
}

int usporediDatume(Datum d1, Datum d2) {
    if (d1.godina != d2.godina) return d1.godina - d2.godina;
    if (d1.mjesec != d2.mjesec) return d1.mjesec - d2.mjesec;
    return d1.dan - d2.dan;
}

int unesiSortiranoRacun(PozicijaRacun glavaRacuna, PozicijaRacun noviRacun) {
    PozicijaRacun trenutni = glavaRacuna;

    while (trenutni->next != NULL && usporediDatume(trenutni->next->datum, noviRacun->datum) < 0) {
        trenutni = trenutni->next;
    }

    noviRacun->next = trenutni->next;
    trenutni->next = noviRacun;

    return 0;
}

int dodajArtiklSortirano(PozicijaArtikl glavaArtikla, PozicijaArtikl noviArtikl) {
    PozicijaArtikl trenutni = glavaArtikla;

    while (trenutni->next != NULL && strcmp(trenutni->next->naziv, noviArtikl->naziv) < 0) {
        trenutni = trenutni->next;
    }

    noviArtikl->next = trenutni->next;
    trenutni->next = noviArtikl;

    return 0;
}

int ucitajJedanRacun(const char* imeRacuna, PozicijaRacun glavaRacuna) {
    FILE* datRacun = fopen(imeRacuna, "r");
    if (!datRacun) {
        printf("Upozorenje: Nije moguce otvoriti datoteku racuna: %s\n", imeRacuna);
        return -1;
    }

    Datum d;
    if (fscanf(datRacun, " %d-%d-%d", &d.godina, &d.mjesec, &d.dan) != 3) {
        fclose(datRacun);
        return -2;
    }

    PozicijaRacun noviRacun = stvoriRacun(d);
    if (!noviRacun) {
        fclose(datRacun);
        return -3;
    }

    char nazivArtikla[MAX_SIZE];
    int kolicina;
    double cijena;
    while (fscanf(datRacun, " %1023s %d %lf", nazivArtikla, &kolicina, &cijena) == 3) {
        PozicijaArtikl noviArtikl = stvoriArtikl(nazivArtikla, kolicina, cijena);
        if (noviArtikl) {
            dodajArtiklSortirano(noviRacun->glavaArtikla, noviArtikl);
        }
    }

    fclose(datRacun);
    unesiSortiranoRacun(glavaRacuna, noviRacun);
    return 0;
}

int ucitajRacune(PozicijaRacun glavaRacuna, const char* nazivDatotekeRacuni) {
    FILE* datRacuni = fopen(nazivDatotekeRacuni, "r");
    if (!datRacuni) {
        printf("Greska pri otvaranju datoteke %s!\n", nazivDatotekeRacuni);
        return -1;
    }

    char imeRacuna[MAX_SIZE];
    while (fscanf(datRacuni, " %1023s", imeRacuna) == 1) {
        ucitajJedanRacun(imeRacuna, glavaRacuna);
    }

    fclose(datRacuni);
    return 0;
}

int oslobodiMemoriju(PozicijaRacun glavaRacuna) {
    PozicijaRacun tempRacun = glavaRacuna->next;
    while (tempRacun != NULL) {
        PozicijaArtikl tempArtikl = tempRacun->glavaArtikla->next;
        while (tempArtikl != NULL) {
            PozicijaArtikl zaBrisanjeArtikla = tempArtikl;
            tempArtikl = tempArtikl->next;
            free(zaBrisanjeArtikla);
        }
        free(tempRacun->glavaArtikla);

        PozicijaRacun zaBrisanjeRacuna = tempRacun;
        tempRacun = tempRacun->next;
        free(zaBrisanjeRacuna);
    }
    return 0;
}