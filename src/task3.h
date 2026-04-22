#define TASK3_H

#include <stdio.h>
#include <stdlib.h>

#define MAX_SYM 5

typedef struct StockList {
    char symbol[MAX_SYM];
    int id;
    struct StockList *next;
} StockList;

typedef struct TreeNode {
    StockList *stocks;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode* create_tree_node();
void add_to_stock_list(TreeNode* node, char* name, int id);
void insert_stock(TreeNode* root, char* name, int id, int* path, int path_len);
void find_mirrors(TreeNode* root, char* name, int id, int* path, int path_len, FILE* g);
void free_tree(TreeNode* root);