#include "tema.h"

int main(int argc,char *argv[]) {
    if (argc < 3) return 1;
    FILE* f=fopen(argv[1],"r");//in
    FILE* g=fopen(argv[2],"w");//out
    if(f==NULL || g==NULL){
        printf("Nu s au deschis fisierele");
        exit(1);
    }
    int number=fileNumber(argv[1]);

    //task1

    if(number>=1 && number<=5){
    int N=0;
    fscanf(f,"%d", &N);
    double Rf=0.0;
    double rand_mediu;
    double vlt;//volatilitate
    double S;//Sharpe ratio
    LIST *head = create_list(f,N);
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

    }

    //task2
    
    else if(number>=6 && number <=10){
        Stack market1, market2, market3;
        market1 = NULL;
        market2 = NULL;
        market3 = NULL;
    }

    //task3
    
    else if(number>=11 && number <=15){

    }

    //task4
    
    else if(number>=16 && number <=20){

    }
    fclose(f);
    fclose(g);
    return 0;

}