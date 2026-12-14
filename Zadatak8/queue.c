#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

int pushQueue(queuePos head, treePos el) {
    queuePos temp = head;
    queuePos noviEl = NULL;

    if (head == NULL || el == NULL) {
        return -1;
    }

    while (temp->next != NULL) {
        temp = temp->next;
    }

    noviEl = (queuePos)malloc(sizeof(struct queue));
    if (noviEl == NULL) {
        printf("Greska pri alokaciji memorije u redu!\n");
        return -1;
    }

    noviEl->el = el;
    noviEl->next = NULL;
    temp->next = noviEl;

    return 0;
}

treePos popQueue(queuePos head) {
    queuePos first = NULL;
    treePos currEl = NULL;

    if (head == NULL || head->next == NULL) {
        return NULL;
    }

    first = head->next;
    head->next = first->next;
    currEl = first->el;
    free(first);

    return currEl;
}

int emptyQueueCheck(queuePos head) {
    if (head == NULL || head->next == NULL) {
        return 1;
    }

    return 0;
}