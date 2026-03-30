#include "tema.h"

int main(int argc,char *argv[]) {
    FILE* f=fopen(argv[1],"r");//in
    FILE* g=fopen(argv[2],"w");//out

    int N=0;
    fscanf(f,"%d", &N);
    double Rf=0.0;
    double rand_mediu;
    double vlt;//volatilitate
    double S;//Sharpe ratio
    Node *head = create_list(f,N);
    
    //daca nu se creaza lista se inchide programu
    if(head==NULL){
        printf("nu s a facut lista");
        fclose(f);
        fclose(g);
        exit(1);
    }

    //calculare randament mediu
    rand_mediu=(1.0/(N-1.0))*sum_rand(head);

    //calculare volatilitate
    vlt=sqrt((1.0/(N-1.0))*volatility(rand_mediu,head));

    //calculare sharpe
    S=(rand_mediu+Rf)/vlt;

    //afisarea randamentului mediu,volatilitatii si a lui Sharpe
    fprintf(g, "%.3lf\n", ((int)(rand_mediu * 1000)) / 1000.0);
    fprintf(g, "%.3lf\n", ((int)(vlt * 1000)) / 1000.0);
    fprintf(g, "%.3lf\n", ((int)(S * 1000)) / 1000.0);

    free_list(head);
    fclose(f);
    fclose(g);
    return 0;
}