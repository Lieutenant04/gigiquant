#define TASK4_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int num;
    int den;
}Frac;

int cmmdc(int a,int b);
Frac simplify(Frac f);
Frac sumFrac(Frac f1,Frac f2);
Frac multFrac(Frac f1,Frac f2);
void printFrac(FILE* f, FILE* g,int* is_first);
void task4(FILE* f, FILE* g);