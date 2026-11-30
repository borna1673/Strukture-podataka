#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "racuni.h"
#include "upiti.h"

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