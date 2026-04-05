#include "task1.h"
#include "task2.h"

//==============TASK1==============
LIST* create_list(FILE *f,int N) {
    if(N<=0)return NULL;

    LIST *head=(LIST*)malloc(sizeof(LIST));
    
    //primul termn fara randament
    fscanf(f,"%lf",&head->valoare);
    head->randament=0.0; 
    head->next=NULL;
    int i;
    LIST *curent=head;

    //restul
    for (i=1;i<N;i++) {
        LIST *nou=(LIST*)malloc(sizeof(LIST));
        fscanf(f,"%lf",&nou->valoare);
        nou->randament=(nou->valoare - curent->valoare)/curent->valoare;
        nou->next=NULL;
        curent->next=nou;
        curent=curent->next;
    }
    return head;
}
//suma randamente
double sum_rand(LIST *head){
    
    LIST *p=head->next;
    double sum=0.0;
    while(p!=NULL){
        sum+=p->randament;
        p=p->next;
    }
    return sum;
}
//miu e notat randamentul mediu in pdf
//suma patrata a diferentelor dintre randament fiecaruie si cel mediu
double volatility(double miu,LIST *head){
    LIST *p=head->next;
    double sum_dif=0.0;
    while(p!=NULL){
        sum_dif+=(p->randament-miu)*(p->randament-miu);
        p=p->next;
    }

    return sum_dif;
}

void free_list(LIST *head){
    LIST *curent=head;
    LIST *urmator;
    while(curent!=NULL){
        urmator=curent->next;
        free(curent);
        curent=urmator;
    }
}


//==============TASK2==============
void push2(Stack *s,double val_new){
    ARBI *new=(ARBI*)malloc(sizeof(ARBI));
    new->val=val_new;
    new->next=s->top;
    s->top=new;
}

double pop2(Stack *s){
    if(s->top==NULL)return -1.0;

    ARBI* up=s->top;
    double val_ext= up->val;

    s->top=s->top->next;

    free(up);

    return val_ext;
}

int isEmpty(const Stack *s){
    return (s->top==NULL) ? 1 : 0;
}

int find_min_day(int a, int b, int c) {
    int min = a;
    if (b < min) min = b;
    if (c < min) min = c;
    return min;
}

void free_stack(Stack *s){
    while(!isEmpty(s))
        pop2(s);
}

int build_stack(FILE *f,Stack *s,char *city_name){
    double cost=0.0;
    int days=0;
    if(fscanf(f,"%49[^\n]",city_name)!=1)
        return 0;

    while(fscanf(f,"%lf",&cost)==1){
        push2(s,cost);
        days++;
    }
    return days;
}






//==============TASK3==============










//==============TASK4==============








//UNIVERSAL
int fileNumber(const char *fileName){
        //cauta ultimul caracter / 
    const char *baza=strrchr(fileName,'/');

    //il mutam cu unu la dreapta
    if(baza!=NULL)
        baza++;
    //daca e fisier dataX.in din prima doar il copiem
           else{
            baza=fileName;
        }
    
    const char *p = strstr(baza, "data");
    if(p!=NULL){
        p+=4;
        //schimba numerele din char in int si la prima intalnire cu o litera se opreste
        return atoi(p);
    }
    return -1;
}
