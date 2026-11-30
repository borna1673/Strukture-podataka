#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "upiti.h"

int izvrsiZadatakRazdoblje(PozicijaRacun glavaRacuna) {
    char trazeniArtikl[MAX_SIZE];
    Datum dOd, dDo;
    double ukupnoNovca = 0.0;
    int ukupnoKolicina = 0;

    printf("Unesite naziv artikla: ");
    scanf(" %1023s", trazeniArtikl);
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
    scanf(" %1023s", trazeniArtikl);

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
                snprintf(najArtikl, MAX_SIZE, "%s", tempArtikl->naziv);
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
        printf("Datum: %04d-%02d-%02d | Iznos: %.2f EUR\n",
            najRacun->datum.godina, najRacun->datum.mjesec, najRacun->datum.dan, najveciIznos);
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
        printf("            IZBORNIK - UPITI            \n");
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