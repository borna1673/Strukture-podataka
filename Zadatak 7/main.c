#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "dir_tree.h"

int main() {
    Stack headStack;
    dirPosition root = NULL;
    dirPosition currentDir = NULL;
    int choice = 0;
    char tempName[MAX_NAME];

    headStack.dirLevel = NULL;
    headStack.next = NULL;

    root = createDir("root");
    if (!root) {
        return -1;
    }

    if (push(&headStack, root) != 0) {
        freeTree(root);
        return -1;
    }

    currentDir = root;

    do {
        printf("\nTrenutni direktorij: %s\n", currentDir->name);
        printf("1 - md (novi direktorij)\n");
        printf("2 - cd dir (ulazak u direktorij)\n");
        printf("3 - cd.. (povratak u prethodni direktorij)\n");
        printf("4 - dir (ispis strukture direktorija)\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
        case 1:
            printf("Unesite ime novog direktorija: ");
            scanf(" %127s", tempName);
            makeDir(currentDir, tempName);
            break;

        case 2:
            printf("Unesite ime direktorija u koji zelite uci: ");
            scanf(" %127s", tempName);
            currentDir = changeDir(&headStack, currentDir, tempName);
            break;

        case 3:
            if (pop(&headStack) == 0) {
                currentDir = headStack.next->dirLevel;
            }
            break;

        case 4:
            printf("\nSadrzaj direktorija:\n");
            printDir(currentDir, 0);
            break;

        case 5:
            freeStack(&headStack);
            freeTree(root);
            printf("Memorija je oslobodena. Izlaz iz programa.\n");
            break;

        default:
            printf("Nepostojeca opcija, pokusajte ponovno.\n");
            break;
        }
    } while (choice != 5);

    return 0;
}