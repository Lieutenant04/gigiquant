#define TEMA_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct LIST {
    double valoare;
    double randament;
    struct LIST *next;
};

typedef struct LIST Node;

Node* create_list(FILE *f,int N);

double sum_rand(Node *head);

double volatility(double miu,Node *head);

void free_list(Node *head);