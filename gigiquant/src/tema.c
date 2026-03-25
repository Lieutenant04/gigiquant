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

int main() {
    int N;
    scanf("%d", &N);
    double Rf=0.0;
    double rand_mediu;
    double vlt;//volatilitate
    double S;//Sharpe ratio
    Node *head = create_list(N);
    
    //daca nu se creaza lista se inchide programu
    if(head==NULL){
        printf("nu s a facut lista");
        exit(1);
    }

    //calculare randament mediu
    rand_mediu=(1.0/(N-1.0))*sum_rand(head);

    //calculare volatilitate
    vlt=sqrt((1.0/(N-1.0))*volatility(rand_mediu,head));

    //calculare sharpe
    S=(rand_mediu+Rf)/vlt;

    //afisarea randamentului mediu,volatilitatii si a lui Sharpe
    printf("%.3lf",((int)(rand_mediu*1000))*1.0/1000);
    printf("\n%.3lf",((int)(vlt*1000))*1.0/1000);
    printf("\n%.3lf",((int)(S*1000))*1.0/1000);

    free_list(head);
    return 0;
}