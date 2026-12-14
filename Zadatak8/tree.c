#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "tree.h"
#include "queue.h"



treePos insertTree(treePos root, int value) {
    if (root == NULL) {
        return createEl(value);
    }

    if (value < root->value) {
        root->left = insertTree(root->left, value);
    }
    else if (value > root->value) {
        root->right = insertTree(root->right, value);
    }

    return root;
}

treePos createEl(int value) {
    treePos noviEl = (treePos)malloc(sizeof(struct tree));
    if (noviEl == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }

    noviEl->value = value;
    noviEl->left = NULL;
    noviEl->right = NULL;

    return noviEl;
}

treePos findMin(treePos root) {
    if (root == NULL) {
        return NULL;
    }

    if (root->left == NULL) {
        return root;
    }

    return findMin(root->left);
}

treePos delTree(treePos root, int value) {
    treePos temp = NULL;

    if (root == NULL) {
        return NULL;
    }

    if (value < root->value) {
        root->left = delTree(root->left, value);
        return root;
    }

    if (value > root->value) {
        root->right = delTree(root->right, value);
        return root;
    }

    if (root->left != NULL && root->right != NULL) {
        temp = findMin(root->right);
        root->value = temp->value;
        root->right = delTree(root->right, root->value);
        return root;
    }

    if (root->left == NULL) {
        temp = root->right;
        free(root);
        return temp;
    }

    temp = root->left;
    free(root);
    return temp;
}

treePos findEl(treePos root, int value) {
    if (root == NULL) {
        return NULL;
    }

    if (value == root->value) {
        return root;
    }

    if (value < root->value) {
        return findEl(root->left, value);
    }

    return findEl(root->right, value);
}

int printInorder(treePos root) {
    if (root == NULL) {
        return 0;
    }

    printInorder(root->left);
    printf("%d ", root->value);
    printInorder(root->right);

    return 0;
}

int printPreorder(treePos root) {
    if (root == NULL) {
        return 0;
    }

    printf("%d ", root->value);
    printPreorder(root->left);
    printPreorder(root->right);

    return 0;
}

int printPostorder(treePos root) {
    if (root == NULL) {
        return 0;
    }

    printPostorder(root->left);
    printPostorder(root->right);
    printf("%d ", root->value);

    return 0;
}

int printLevelOrder(treePos root) {
    queuePos head = NULL;
    treePos curr = NULL;

    if (root == NULL) {
        return 0;
    }

    head = (queuePos)malloc(sizeof(struct queue));
    if (head == NULL) {
        printf("Greska pri alokaciji glave reda!\n");
        return -1;
    }

    head->el = NULL;
    head->next = NULL;

    pushQueue(head, root);

    while (!emptyQueueCheck(head)) {
        curr = popQueue(head);
        printf("%d ", curr->value);

        if (curr->left != NULL) {
            pushQueue(head, curr->left);
        }

        if (curr->right != NULL) {
            pushQueue(head, curr->right);
        }
    }

    free(head);
    return 0;
}

treePos freeTree(treePos root) {
    if (root == NULL) {
        return NULL;
    }

    root->left = freeTree(root->left);
    root->right = freeTree(root->right);
    free(root);

    return NULL;
}