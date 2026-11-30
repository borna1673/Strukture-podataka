#ifndef RACUNI_H
#define RACUNI_H

#define MAX_SIZE 1024

typedef struct artikl* PozicijaArtikl;
typedef struct racun* PozicijaRacun;

typedef struct artikl {
    char naziv[MAX_SIZE];
    int kolicina;
    double cijena;
    PozicijaArtikl next;
} Artikl;

typedef struct datum {
    int godina;
    int mjesec;
    int dan;
} Datum;

typedef struct racun {
    Datum datum;
    PozicijaArtikl glavaArtikla;
    PozicijaRacun next;
} Racun;

PozicijaArtikl stvoriArtikl(const char* naziv, int kolicina, double cijena);
PozicijaRacun stvoriRacun(Datum d);
int usporediDatume(Datum d1, Datum d2);
int unesiSortiranoRacun(PozicijaRacun glavaRacuna, PozicijaRacun noviRacun);
int dodajArtiklSortirano(PozicijaArtikl glavaArtikla, PozicijaArtikl noviArtikl);
int ucitajJedanRacun(const char* imeRacuna, PozicijaRacun glavaRacuna);
int ucitajRacune(PozicijaRacun glavaRacuna, const char* nazivDatotekeRacuni);
int oslobodiMemoriju(PozicijaRacun glavaRacuna);

#endif
