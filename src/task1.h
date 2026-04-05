#define TEMA_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>//pt isdigit
#include <string.h>

typedef struct LIST {
    double valoare;
    double randament;
    struct LIST *next;
}LIST;

LIST* create_list(FILE *f,int N);
double sum_rand(LIST *head);
double volatility(double miu,LIST *head);
void free_list(LIST *head);

//UNIVERSAL
int  fileNumber(const char *fileName);