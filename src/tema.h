#define TEMA_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>//pt isdigit
#include <string.h>

//task1
typedef struct LIST {
    double valoare;
    double randament;
    struct LIST *next;
}LIST;

LIST* create_list(FILE *f,int N);
double sum_rand(LIST *head);
double volatility(double miu,LIST *head);
void free_list(LIST *head);

//task2
typedef struct ARBI{
    double val;
    struct ARBI *next;
}ARBI;

typedef struct{
    ARBI *top;
}Stack;

void push2(Stack *s,double val_new);
double pop2(Stack *s);
int isEmpty(Stack *s);
int find_min_day(int a,int b,int c);
void free_stack(Stack *s);

//UNIVERSAL
int  fileNumber(const char *fileName);