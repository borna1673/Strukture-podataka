/*6. Napisati program koji čita datoteku racuni.txt u kojoj su zapisani nazivi svih datoteka koji predstavljaju pojedini račun.
Na početku svake datoteke je zapisan datum u kojem vremenu je račun izdat u formatu YYYY-MM-DD. 
Svaki sljedeći red u datoteci predstavlja artikl u formatu naziv, količina, cijena. 
Potrebno je formirati vezanu listu računa sortiranu po datumu. 
Svaki čvor vezane liste sadržava vezanu listu artikala sortiranu po nazivu artikla.
Nakon toga potrebno je omogućiti upit kojim će korisnik saznati koliko je novaca sveukupno potrošeno na specifični artikl
u određenom vremenskom razdoblju i u kojoj je količini isti kupljen.*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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





PozicijaArtikl stvoriArtikl(char* naziv, int kolicina, double cijena);
PozicijaRacun stvoriRacun(Datum d);
int usporediDatume(Datum d1, Datum d2);
int unesiSortiranoRacun(PozicijaRacun glavaRacuna, PozicijaRacun noviRacun);
int dodajArtiklSortirano(PozicijaArtikl glavaArtikla, PozicijaArtikl noviArtikl);
int ucitajJedanRacun(char* imeRacuna, PozicijaRacun glavaRacuna);
int ucitajRacune(PozicijaRacun glavaRacuna, char* nazivDatotekeRacuni);
int oslobodiMemoriju(PozicijaRacun glavaRacuna);

int izvrsiZadatakRazdoblje(PozicijaRacun glavaRacuna);
int izvrsiIspisRacuna(PozicijaRacun glavaRacuna);
int izvrsiUkupnoArtikl(PozicijaRacun glavaRacuna);
int izvrsiNajviseKupljenArtikl(PozicijaRacun glavaRacuna);
int izvrsiRacunNajvecaVrijednost(PozicijaRacun glavaRacuna);
int upit(PozicijaRacun glavaRacuna);






int main() {
    Racun glavaRacuna;
    glavaRacuna.next = NULL;

    if (ucitajRacune(&glavaRacuna, "racuni.txt") == 0) {
        printf("\n");
    }

    upit(&glavaRacuna);

    oslobodiMemoriju(&glavaRacuna);

    return 0;
}







PozicijaArtikl stvoriArtikl(char* naziv, int kolicina, double cijena) {
    PozicijaArtikl novi = (PozicijaArtikl)malloc(sizeof(Artikl));
    if (!novi) {
        printf("Greska pri alokaciji memorije za artikl!\n");
        return NULL;
    }
    strcpy(novi->naziv, naziv);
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


int ucitajJedanRacun(char* imeRacuna, PozicijaRacun glavaRacuna) {
    FILE* datRacun = fopen(imeRacuna, "r");
    if (!datRacun) {
        printf("Upozorenje: Nije moguce otvoriti datoteku racuna: %s\n", imeRacuna);
        return -1;
    }

    Datum d;
    if (fscanf(datRacun, "%d %d %d", &d.godina, &d.mjesec, &d.dan) != 3) {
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
    while (fscanf(datRacun, "%s %d %lf", nazivArtikla, &kolicina, &cijena) == 3) {
        PozicijaArtikl noviArtikl = stvoriArtikl(nazivArtikla, kolicina, cijena);
        if (noviArtikl) {
            dodajArtiklSortirano(noviRacun->glavaArtikla, noviArtikl);
        }
    }

    fclose(datRacun);
    unesiSortiranoRacun(glavaRacuna, noviRacun);
    return 0;
}


int ucitajRacune(PozicijaRacun glavaRacuna, char* nazivDatotekeRacuni) {
    FILE* datRacuni = fopen(nazivDatotekeRacuni, "r");
    if (!datRacuni) {
        printf("Greska pri otvaranju datoteke %s!\n", nazivDatotekeRacuni);
        return -1;
    }

    char imeRacuna[MAX_SIZE];
    while (fscanf(datRacuni, "%s", imeRacuna) == 1) {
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


int izvrsiZadatakRazdoblje(PozicijaRacun glavaRacuna) {
    char trazeniArtikl[MAX_SIZE];
    Datum dOd, dDo;
    double ukupnoNovca = 0.0;
    int ukupnoKolicina = 0;

    printf("Unesite naziv artikla: ");
    scanf("%s", trazeniArtikl);
    printf("Unesite pocetni datum (godina mjesec dan): ");
    scanf("%d %d %d", &dOd.godina, &dOd.mjesec, &dOd.dan);
    printf("Unesite zavrsni datum (godina mjesec dan): ");
    scanf("%d %d %d", &dDo.godina, &dDo.mjesec, &dDo.dan);

    PozicijaRacun tempRacun = glavaRacuna->next;
    while (tempRacun != NULL) {
        if (usporediDatume(tempRacun->datum, dOd) >= 0 && usporediDatume(tempRacun->datum, dDo) <= 0) {
            PozicijaArtikl tempArtikl = tempRacun->glavaArtikla->next;
            while (tempArtikl != NULL) {
                if (strcmp(tempArtikl->naziv, trazeniArtikl) == 0) {
                    ukupnoKolicina += tempArtikl->kolicina;
                    ukupnoNovca += tempArtikl->kolicina * tempArtikl->cijena;
                }
                tempArtikl = tempArtikl->next;
            }
        }
        tempRacun = tempRacun->next;
    }

    printf("\n--- REZULTATI PRETRAGE ---\n");
    printf("Artikl: %s | Kolicina: %d | Potroseno: %.2f EUR\n", trazeniArtikl, ukupnoKolicina, ukupnoNovca);
    return 0;
}

int izvrsiIspisRacuna(PozicijaRacun glavaRacuna) {
    printf("\n--- POPIS SVIH RACUNA I NJIHOVI IZNOSI ---\n");
    PozicijaRacun tempRacun = glavaRacuna->next;
    int brojac = 1;
    double sveukupnoNovca = 0.0;

    while (tempRacun != NULL) {
        double iznosRacuna = 0.0;
        PozicijaArtikl tempArtikl = tempRacun->glavaArtikla->next;
        while (tempArtikl != NULL) {
            iznosRacuna += tempArtikl->kolicina * tempArtikl->cijena;
            tempArtikl = tempArtikl->next;
        }

        printf("Racun %d (%04d-%02d-%02d) -> Iznos: %.2f EUR\n",
            brojac++, tempRacun->datum.godina, tempRacun->datum.mjesec, tempRacun->datum.dan, iznosRacuna);

        sveukupnoNovca += iznosRacuna;
        tempRacun = tempRacun->next;
    }
    printf("----------------------------------------\n");
    printf("SVEUKUPNO POTROSENO NA SVIM RACUNIMA: %.2f EUR\n", sveukupnoNovca);
    return 0;
}

int izvrsiUkupnoArtikl(PozicijaRacun glavaRacuna) {
    char trazeniArtikl[MAX_SIZE];
    double ukupnoNovca = 0.0;
    int ukupnoKolicina = 0;

    printf("Unesite naziv artikla: ");
    scanf("%s", trazeniArtikl);

    PozicijaRacun tempRacun = glavaRacuna->next;
    while (tempRacun != NULL) {
        PozicijaArtikl tempArtikl = tempRacun->glavaArtikla->next;
        while (tempArtikl != NULL) {
            if (strcmp(tempArtikl->naziv, trazeniArtikl) == 0) {
                ukupnoKolicina += tempArtikl->kolicina;
                ukupnoNovca += tempArtikl->kolicina * tempArtikl->cijena;
            }
            tempArtikl = tempArtikl->next;
        }
        tempRacun = tempRacun->next;
    }

    printf("\n--- UKUPNO ZA ARTIKL ---\n");
    printf("Artikl: %s | Kolicina: %d | Ukupno novca: %.2f EUR\n", trazeniArtikl, ukupnoKolicina, ukupnoNovca);
    return 0;
}

int izvrsiNajviseKupljenArtikl(PozicijaRacun glavaRacuna) {
    char najArtikl[MAX_SIZE] = "Nema artikala";
    int maxKolicina = -1;

    PozicijaRacun tempRacun = glavaRacuna->next;
    while (tempRacun != NULL) {
        PozicijaArtikl tempArtikl = tempRacun->glavaArtikla->next;
        while (tempArtikl != NULL) {
            int trenutnaKolicinaArtikla = 0;
            PozicijaRacun unutarnjiRacun = glavaRacuna->next;
            while (unutarnjiRacun != NULL) {
                PozicijaArtikl unutarnjiArtikl = unutarnjiRacun->glavaArtikla->next;
                while (unutarnjiArtikl != NULL) {
                    if (strcmp(unutarnjiArtikl->naziv, tempArtikl->naziv) == 0) {
                        trenutnaKolicinaArtikla += unutarnjiArtikl->kolicina;
                    }
                    unutarnjiArtikl = unutarnjiArtikl->next;
                }
                unutarnjiRacun = unutarnjiRacun->next;
            }

            if (trenutnaKolicinaArtikla > maxKolicina) {
                maxKolicina = trenutnaKolicinaArtikla;
                strcpy(najArtikl, tempArtikl->naziv);
            }

            tempArtikl = tempArtikl->next;
        }
        tempRacun = tempRacun->next;
    }

    if (maxKolicina != -1) {
        printf("\n--- NAJVISE KUPLJEN ARTIKL ---\n");
        printf("Artikl: %s | Ukupno kupljena kolicina: %d kom\n", najArtikl, maxKolicina);
    }
    else {
        printf("Nema artikala u sustavu.\n");
    }
    return 0;
}

int izvrsiRacunNajvecaVrijednost(PozicijaRacun glavaRacuna) {
    PozicijaRacun tempRacun = glavaRacuna->next;
    PozicijaRacun najRacun = NULL;
    double najveciIznos = -1.0;

    while (tempRacun != NULL) {
        double iznosRacuna = 0.0;
        PozicijaArtikl tempArtikl = tempRacun->glavaArtikla->next;
        while (tempArtikl != NULL) {
            iznosRacuna += tempArtikl->kolicina * tempArtikl->cijena;
            tempArtikl = tempArtikl->next;
        }
        if (iznosRacuna > najveciIznos) {
            najveciIznos = iznosRacuna;
            najRacun = tempRacun;
        }
        tempRacun = tempRacun->next;
    }

    if (najRacun != NULL) {
        printf("\n--- RACUN S NAJVECOM VRIJEDNOSCU ---\n");
        printf("Datum: %04d-%02d-%02d | Iznos: %.2f EUR\n", najRacun->datum.godina, najRacun->datum.mjesec, najRacun->datum.dan, najveciIznos);
    }
    else {
        printf("Nema racuna u sustavu.\n");
    }
    return 0;
}

int upit(PozicijaRacun glavaRacuna) {
    int izbor = 0;

    while (izbor != 6) {
        printf("\n========================================\n");
        printf("           IZBORNIK - UPITI             \n");
        printf("========================================\n");
        printf("1. Potrosnja artikla u razdoblju (Zadatak)\n");
        printf("2. Ispis svih racuna sa iznosima i ukupno\n");
        printf("3. Ukupna potrosnja za specificni artikl\n");
        printf("4. Najvise kupljen artikl (po kolicini)\n");
        printf("5. Racun s najvecom vrijednoscu\n");
        printf("6. Izlaz iz programa\n");
        printf("Unesite svoj izbor: ");

        if (scanf("%d", &izbor) != 1) {
            printf("Neispravan unos!\n");
            while (getchar() != '\n');
            continue;
        }

        if (izbor == 1) {
            izvrsiZadatakRazdoblje(glavaRacuna);
        }
        else if (izbor == 2) {
            izvrsiIspisRacuna(glavaRacuna);
        }
        else if (izbor == 3) {
            izvrsiUkupnoArtikl(glavaRacuna);
        }
        else if (izbor == 4) {
            izvrsiNajviseKupljenArtikl(glavaRacuna);
        }
        else if (izbor == 5) {
            izvrsiRacunNajvecaVrijednost(glavaRacuna);
        }
        else if (izbor == 6) {
            printf("Izlaz iz programa.\n");
        }
        else {
            printf("Krivi izbor, pokusajte ponovno.\n");
        }
    }

    return 0;
}