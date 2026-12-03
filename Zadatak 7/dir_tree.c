#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dir_tree.h"

dirPosition createDir(char* name) {
    dirPosition newDir = (dirPosition)malloc(sizeof(Directory));
    if (!newDir) {
        printf("Greska pri alokaciji memorije za direktorij!\n");
        return NULL;
    }

    newDir->name = (char*)malloc((strlen(name) + 1) * sizeof(char));
    if (!newDir->name) {
        printf("Greska pri alokaciji memorije za ime!\n");
        free(newDir);
        return NULL;
    }

    strcpy(newDir->name, name);
    newDir->next = NULL;
    newDir->subDirPos = NULL;

    return newDir;
}

int makeDir(dirPosition currentDir, char* name) {
    dirPosition newDir = NULL;
    dirPosition temp = NULL;
    dirPosition prev = NULL;

    if (!currentDir) {
        return -1;
    }

    temp = currentDir->subDirPos;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            printf("Direktorij '%s' vec postoji!\n", name);
            return -1;
        }
        prev = temp;
        temp = temp->next;
    }

    newDir = createDir(name);
    if (!newDir) {
        return -1;
    }

    if (prev == NULL) {
        currentDir->subDirPos = newDir;
    }
    else {
        prev->next = newDir;
    }

    return 0;
}

int push(stackPosition headStack, dirPosition dir) {
    stackPosition newElement = (stackPosition)malloc(sizeof(Stack));
    if (!newElement) {
        printf("Greska pri alokaciji memorije za stog!\n");
        return -1;
    }

    newElement->dirLevel = dir;
    newElement->next = headStack->next;
    headStack->next = newElement;

    return 0;
}

int pop(stackPosition headStack) {
    stackPosition temp = NULL;

    if (headStack->next == NULL || headStack->next->next == NULL) {
        printf("Vec ste u korijenskom (root) direktoriju!\n");
        return -1;
    }

    temp = headStack->next;
    headStack->next = temp->next;
    free(temp);

    return 0;
}

dirPosition changeDir(stackPosition headStack, dirPosition currentDir, char* name) {
    dirPosition temp = NULL;

    if (!currentDir) {
        return NULL;
    }

    temp = currentDir->subDirPos;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            if (push(headStack, temp) == 0) {
                return temp;
            }
            return currentDir;
        }
        temp = temp->next;
    }

    printf("Direktorij '%s' ne postoji!\n", name);
    return currentDir;
}

int printDir(dirPosition current, int depth) {
    dirPosition currSubDir = NULL;
    int i = 0;

    if (!current) {
        return -1;
    }

    for (i = 0; i < depth; i++) {
        printf("  ");
    }
    if (depth > 0) {
        printf("|-- ");
    }
    printf("%s\n", current->name);

    currSubDir = current->subDirPos;
    while (currSubDir != NULL) {
        printDir(currSubDir, depth + 1);
        currSubDir = currSubDir->next;
    }

    return 0;
}

int freeTree(dirPosition root) {
    if (!root) {
        return 0;
    }

    freeTree(root->subDirPos);
    freeTree(root->next);

    free(root->name);
    free(root);

    return 0;
}

int freeStack(stackPosition headStack) {
    stackPosition temp = NULL;

    if (!headStack) {
        return -1;
    }

    while (headStack->next != NULL) {
        temp = headStack->next;
        headStack->next = temp->next;
        free(temp);
    }

    return 0;
}