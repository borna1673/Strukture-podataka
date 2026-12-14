#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "tree.h"
#include "menu.h"

int main() {
    treePos root = NULL;
    int choice = 0;

    while (1) {
        printMenu(choice);
        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos!\n");
            root = freeTree(root);
            return -1;
        }

        if (choice == 0) {
            root = freeTree(root);
            printf("Izlaz iz programa.\n");
            return 0;
        }

        root = handleChoice(root, choice);
    }

    return 0;
}