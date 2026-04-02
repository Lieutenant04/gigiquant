#include "tema.h"



//==============TASK1==============
Node* create_list(FILE *f,int N) {
    if(N<=0)return NULL;

    Node *head=(Node*)malloc(sizeof(Node));
    
    //primul termn fara randament
    fscanf(f,"%lf",&head->valoare);
    head->randament=0.0; 
    head->next=NULL;
    int i;
    Node *curent=head;

    //restul
    for (i=1;i<N;i++) {
        Node *nou=(Node*)malloc(sizeof(Node));
        fscanf(f,"%lf",&nou->valoare);
        nou->randament=(nou->valoare - curent->valoare)/curent->valoare;
        nou->next=NULL;
        curent->next=nou;
        curent=curent->next;
    }
    return head;
}
//suma randamente
double sum_rand(Node *head){
    
    Node *p=head->next;
    double sum=0.0;
    while(p!=NULL){
        sum+=p->randament;
        p=p->next;
    }
    return sum;
}
//miu e notat randamentul mediu in pdf
//suma patrata a diferentelor dintre randament fiecaruie si cel mediu
double volatility(double miu,Node *head){
    Node *p=head->next;
    double sum_dif=0.0;
    while(p!=NULL){
        sum_dif+=(p->randament-miu)*(p->randament-miu);
        p=p->next;
    }

    return sum_dif;
}

void free_list(Node *head){
    Node *curent=head;
    Node *urmator;
    while(curent!=NULL){
        urmator=curent->next;
        free(curent);
        curent=urmator;
    }
}


//==============TASK2==============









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
