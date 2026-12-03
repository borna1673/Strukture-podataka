#ifndef DIR_TREE_H
#define DIR_TREE_H

#define MAX_NAME 128

typedef struct directory* dirPosition;
typedef struct stack* stackPosition;

typedef struct directory {
    char* name;
    dirPosition next;
    dirPosition subDirPos;
} Directory;

typedef struct stack {
    dirPosition dirLevel;
    stackPosition next;
} Stack;

dirPosition createDir(char* name);
int makeDir(dirPosition currentDir, char* name);
int push(stackPosition headStack, dirPosition dir);
int pop(stackPosition headStack);
dirPosition changeDir(stackPosition headStack, dirPosition currentDir, char* name);
int printDir(dirPosition current, int depth);
int freeTree(dirPosition root);
int freeStack(stackPosition headStack);

#endif
