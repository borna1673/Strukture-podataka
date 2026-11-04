/*5. Napisati program koji iz datoteke čita postfiks izraz i zatim korištenjem stoga računa rezultat.
Stog je potrebno realizirati preko vezane liste.*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _Stack* Pozicija;
typedef struct _Stack {
    int broj;
    Pozicija next;
} Stack;

int push(Pozicija head, int vrijednost);
int pop(Pozicija head, int* vrijednost);
void izbrisiListu(Pozicija head);

int main() {
    Stack head = { .broj = 0,.next = NULL };
    FILE* datoteka = fopen("izraz.txt", "r");
    if (datoteka == NULL) {
        return 1;
    }
    char token[100];
    int greska = 0;
    while (fscanf(datoteka, "%s", token) == 1) {
        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
            strcmp(token, "*") == 0 || strcmp(token, "/") == 0) {
            if (head.next == NULL || head.next->next == NULL) {
                greska = 1;
                break;
            }
            int op2, op1;
            pop(&head, &op2);
            pop(&head, &op1);
            int rezultat = 0;
            if (strcmp(token, "+") == 0) {
                rezultat = op1 + op2;
            }
            else if (strcmp(token, "-") == 0) {
                rezultat = op1 - op2;
            }
            else if (strcmp(token, "*") == 0) {
                rezultat = op1 * op2;
            }
            else if (strcmp(token, "/") == 0) {
                if (op2 == 0) {
                    greska = 1;
                    break;
                }
                rezultat = op1 / op2;
            }
            push(&head, rezultat);
        }
        else {
            int broj;
            if (sscanf(token, "%d", &broj) != 1) {
                greska = 1;
                break;
            }
            push(&head, broj);
        }
    }
    fclose(datoteka);
    if (greska) {
        izbrisiListu(&head);
        return 1;
    }
    int konacniRezultat;
    if (head.next != NULL && head.next->next == NULL) {
        pop(&head, &konacniRezultat);
        printf("Rezultat: %d\n", konacniRezultat);
    }
    else {
        izbrisiListu(&head);
        return 1;
    }
    izbrisiListu(&head);
    return 0;
}

int push(Pozicija head, int vrijednost) {
    Pozicija novi = (Pozicija)malloc(sizeof(Stack));
    if (novi == NULL) {
        return -1;
    }
    novi->broj = vrijednost;
    novi->next = head->next;
    head->next = novi;
    return 0;
}

int pop(Pozicija head, int* vrijednost) {
    if (head->next == NULL) {
        return -1;
    }
    Pozicija temp = head->next;
    *vrijednost = temp->broj;
    head->next = temp->next;
    free(temp);
    return 0;
}

void izbrisiListu(Pozicija head) {
    Pozicija trenutni = head->next;
    while (trenutni != NULL) {
        Pozicija temp = trenutni;
        trenutni = trenutni->next;
        free(temp);
    }
    head->next = NULL;
}
