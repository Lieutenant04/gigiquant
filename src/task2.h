#define TASK2_H

#include <stdio.h>
#include <stdlib.h>

typedef struct ARBI{
    double val;
    struct ARBI *next;
}ARBI;

typedef struct{
    ARBI *top;
}Stack;

//de adaugat o lista ca sa afisez de la prima la ultima,ca un fel de vector

void push2(Stack *s,double val_new);
double pop2(Stack *s);
int isEmpty(const Stack *s);
int find_min_day(int a,int b,int c);
void free_stack(Stack *s);
int build_stack(FILE *f,Stack *s,char *city_name);
void extraction_arbi(Stack *s1,Stack *s2,Stack *s3,int current_day,FILE *g,char *city1,char *city2,char *city3);//de adaugat