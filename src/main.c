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
        market1.top = NULL;
        market2.top = NULL;
        market3.top = NULL;
        char city1[50],city2[50],city3[50];
        double cost=0.0;
        int days1=0,days2=0,days3=0;
        int min_days=0;
        //creating the stacks
        fscanf(f,"%[^\n]",city1);
        while(fscanf(f,"%lf",&cost)==1){
            push2(&market1,cost);
            days1++;
        }
        fscanf(f,"%[^\n]",city2);
        while(fscanf(f,"%lf",&cost)==1){
            push2(&market2,cost);
            days2++;
        }
        fscanf(f,"%[^\n]",city3);
        while(fscanf(f,"%lf",&cost)==1){
            push2(&market3,cost);
            days3++;
        }
        min_days=find_min_day(days1,days2,days3);





    free_stack(&market1);
    free_stack(&market2);
    free_stack(&market3);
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