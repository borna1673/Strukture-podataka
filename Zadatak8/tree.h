#ifndef TREE_H
#define TREE_H

typedef struct tree* treePos;

struct tree {
    int value;
    treePos left;
    treePos right;
};

treePos insertTree(treePos root, int value);
treePos delTree(treePos root, int value);
treePos findMin(treePos root);
treePos findEl(treePos root, int value);
treePos freeTree(treePos root);
treePos createEl(int value);

int printInorder(treePos root);
int printPreorder(treePos root);
int printPostorder(treePos root);
int printLevelOrder(treePos root);

#endif