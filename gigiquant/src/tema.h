#define TEMA_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>//pt isdigit
#include <string.h>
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

int  fileNumber(const char *fileName);