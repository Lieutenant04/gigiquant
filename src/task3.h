#define TASK3_H

typedef struct StockList{
    char symbol[5];
    sturct StockList *next;
}Stocklist;

typedef struct TreeNode{
    StockList *stocks;
    struct TreeNode *left;
    struct TreeNode *right;
    int depth;
}TreeNode;

