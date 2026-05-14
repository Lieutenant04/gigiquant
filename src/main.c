#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"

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
        int days1=0,days2=0,days3=0;
        int min_days=0;

        //creating the stacks
        days1 = build_stack(f, &market1, city1);
        days2 = build_stack(f, &market2, city2);
        days3 = build_stack(f, &market3, city3);

        min_days=find_min_day(days1,days2,days3);
        //functie pentru verificare arbitraj
        extraction_arbi(&market1, &market2, &market3, min_days, g, city1, city2, city3);




    free_stack(&market1);
    free_stack(&market2);
    free_stack(&market3);
    }

    //task3
    
    else if(number>=11 && number <=15){
        char buffer[1024];
        char names[10][MAX_SYM];
//citim numele actiunilor
        if(fgets(buffer,sizeof(buffer),f)!=NULL){
            int num_stocks = 0;
            const char *aux=strtok(buffer,",\r\n");
            while(aux != NULL && num_stocks <10){
                strcpy(names[num_stocks], aux);
                num_stocks++;
                aux = strtok(NULL,",\r\n");
            }
    }
    //citim pretul de baza
    double prev_prices[10]={0};
    if(fgets(buffer,sizeof(buffer),f)!=NULL){
        const char *aux=strtok(buffer, ",\r\n");
        int index=0;
        while(aux!=NULL && index<10){
            prev_prices[index]=atof(aux);
            index++;
            aux=strtok(NULL,",\r\n");
        }
    }
    //citim valoriile si creem drumuri,0 pt -, 1 pt +
    int *paths[10]={NULL};
    int days=0;
    while(fgets(buffer,sizeof(buffer),f)!=NULL){
        if(strlen(buffer)<5)continue;
        
        const char* token=strtok(buffer,",\r\n");
        int index=0;
        while(token!=NULL && index<10){
            double current_price=atof(token);

            paths[index]=(int*)realloc(paths[index],(days+1)*sizeof(int));
            paths[index][days]=(current_price >= prev_prices[index])? 1 : 0;
            prev_prices[index]=current_price;

            index++;
            token=strtok(NULL,",\r\n");
        }
        days++;
    }
    TreeNode* root=create_tree_node();
    //introducem datele in arbore
    for(int i=0;i<10;i++)
        insert_stock(root,names[i],i,paths[i],days);
    //extragem oglinditele
    int is_first = 1;
    for(int i=0;i<10;i++)
        find_mirrors(root,names[i],i,paths[i],days,g,&is_first);

    //curatam memoria
    for(int i=0;i<10;i++){
        free(paths[i]);
    }
    free_tree(root);
    }


    //task4
    
    else if(number>=16 && number <=20){
        task4(f,g);
    }
    fclose(f);
    fclose(g);
    return 0;

}