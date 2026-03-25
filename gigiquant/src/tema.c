#include <stdio.h>
#include <stdlib.h>
#include <math.h>
struct LIST {
    double valoare;
    double randament;
    struct LIST *next;
};

typedef struct LIST Node;

Node* create_list(int N) {
    if(N<=0)return NULL;

    Node *head=(Node*)malloc(sizeof(Node));
    
    //primul termn fara randament
    scanf("%lf",&head->valoare);
    head->randament=0.0; 
    head->next=NULL;
    int i;
    Node *curent=head;

    //restul
    for (i=1;i<N;i++) {
        Node *nou=(Node*)malloc(sizeof(Node));
        scanf("%lf",&nou->valoare);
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


int main() {
    int N;
    scanf("%d", &N);
    double Rf=0.0;
    double rand_mediu;
    double vlt;//volatilitate
    double S;//Sharpe ratio
    Node *head = create_list(N);
    if(head==NULL){
        printf("nu s a facut lista");
        exit(1);
    }
    
    return 0;
}