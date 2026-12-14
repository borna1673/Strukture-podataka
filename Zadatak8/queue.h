#ifndef QUEUE_H
#define QUEUE_H

#include "tree.h"

typedef struct queue* queuePos;

struct queue {
    treePos el;
    queuePos next;
};

int pushQueue(queuePos head, treePos el);
treePos popQueue(queuePos head);
int emptyQueueCheck(queuePos head);

#endif
