#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "menu.h"

int printMenu(int choice) {
    choice = choice;
    printf("\n--- BINARNO STABLO PRETRAZIVANJA ---\n");
    printf("1 - Unos elementa\n");
    printf("2 - Brisanje elementa\n");
    printf("3 - Pronalazenje elementa\n");
    printf("4 - Ispis inorder\n");
    printf("5 - Ispis preorder\n");
    printf("6 - Ispis postorder\n");
    printf("7 - Ispis level order\n");
    printf("0 - Izlaz\n");
    printf("Odabir: ");
    return 0;
}

treePos handleChoice(treePos root, int choice) {
    treePos found = NULL;
    int val = 0;

    if (choice == 1) {
        printf("Unesi vrijednost za dodati: ");
        scanf("%d", &val);
        return insertTree(root, val);
    }
    else if (choice == 2) {
        printf("Unesi vrijednost za obrisati: ");
        scanf("%d", &val);
        return delTree(root, val);
    }
    else if (choice == 3) {
        printf("Unesi vrijednost za traziti: ");
        scanf("%d", &val);
        found = findEl(root, val);
        if (found != NULL) {
            printf("Pronaden element %d!\n", found->value);
        }
        else {
            printf("Element %d nije pronaden.\n", val);
        }
        return root;
    }
    else if (choice == 4) {
        printf("Inorder: ");
        printInorder(root);
        printf("\n");
        return root;
    }
    else if (choice == 5) {
        printf("Preorder: ");
        printPreorder(root);
        printf("\n");
        return root;
    }
    else if (choice == 6) {
        printf("Postorder: ");
        printPostorder(root);
        printf("\n");
        return root;
    }
    else if (choice == 7) {
        printf("Level order: ");
        printLevelOrder(root);
        printf("\n");
        return root;
    }

    printf("Nepoznata opcija.\n");
    return root;
}