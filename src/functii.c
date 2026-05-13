#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"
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
    if(fscanf(f," %49[^\r\n]",city_name)!=1)
        return 0;

    while(fscanf(f,"%lf",&cost)==1){
        push2(s,cost);
        days++;
    }
    return days;
}

void extraction_arbi(Stack *s1,Stack *s2,Stack *s3,int current_day,FILE *g,const char *city1,const char *city2,const char *city3){
    int zi=1;

    while(!isEmpty(s1) && !isEmpty(s2) && !isEmpty(s3)){
        double p1= pop2(s1);
        double p2= pop2(s2);
        double p3= pop2(s3);

        if(p1==p2 && p3!=p1)
            fprintf(g,"ziua %d - %.2lf - %s\n",zi,fabs(p1-p3),city3);
        if(p1==p3 && p2!=p1)
            fprintf(g,"ziua %d - %.2lf - %s\n",zi,fabs(p1-p2),city2);
        if(p3==p2 && p1!=p2)
            fprintf(g,"ziua %d - %.2lf - %s\n",zi,fabs(p2-p1),city1);
        zi++;
    }
}





//==============TASK3==============
TreeNode* create_tree_node(){
    TreeNode* node=(TreeNode*)malloc(sizeof(TreeNode));
    node->stocks=NULL;
    node->left=NULL;
    node->right=NULL;
    return node;
}

void add_to_stock_list(TreeNode* node,const char* name,int id){
    StockList* new_stock=(StockList*)malloc(sizeof(StockList));
    strcpy(new_stock->symbol,name);
    new_stock->id=id;

    new_stock->next=NULL;
    if(node->stocks==NULL)
        node->stocks=new_stock;
    
        else{
            StockList* current=node->stocks;
            while(current->next!=NULL){
                current=current->next;
            }
            current->next=new_stock;
        }
}

void insert_stock(TreeNode* root,const char* name,int id,const int* path,int path_len){
    TreeNode* current=root;
    for(int i=0;i<path_len;i++){
        if(path[i]==0){
            if(current->left==NULL)current->left=create_tree_node();
            current=current->left;
        }else{
            if(current->right==NULL)current->right=create_tree_node();
            current=current->right;
        }
    }
    add_to_stock_list(current,name,id);
}

void find_mirrors(TreeNode* root,const char* name,int id,const int* path,int path_len,FILE* g,int* is_first){
    TreeNode* current=root;

    for(int i=0;i<path_len;i++){
        int opp=(path[i]==0) ? 1 : 0;

        if(opp==0)current=current->left;
            else current=current->right;

        if(current==NULL)return;
    }

    StockList* s=current->stocks;
    while(s!=NULL){
        //pentru a evita sa apara de 2 ori,doar ca pe invers
        if(id<s->id){
            if (*is_first==1) {
                fprintf(g,"%s-%s",name,s->symbol);
                *is_first = 0;
            }
            else fprintf(g,"\n%s-%s",name,s->symbol);
        }
        s=s->next;
    }
}




void free_tree(TreeNode* root){
    if(root==NULL)return;

    free_tree(root->left);
    free_tree(root->right);

    StockList* current=root->stocks;
    while(current!=NULL){
        StockList* temp=current;
        current=current->next;
        free(temp);
    }

    free(root);
}

//==============TASK4==============

int cmmdc(int a,int b){
    if(a<0)a=-a;
    if(b<0)b=-b;
    while(b!=0){
        int r=a%b;
        a=b;
        b=r;
    }
    return a;
}

Frac simplify(Frac f){
    if(f.num==0){
        f.den=0;
        return f;
    }
    int div= cmmdc(f.num,f.den);
    f.num/=div;
    f.den/=div;
    return f;
}

Frac multFrac(Frac f1,Frac f2){
    Frac res;
    res.num=f1.num*f2.num;
    res.den=f1.den*f2.den;
    return simplify(res);
}

Frac sumFrac(Frac f1,Frac f2){
    Frac res;
    if(f1.num==0)return f2;
    if(f2.num==0)return f1;

    res.num=f1.num*f2.den + f2.num*f1.den;
    res.den=f1.den*f2.den;
    return simplify(res);
}

void printFrac(FILE* g,Frac f,int* is_first){
    if(*is_first==0){
        fprintf(g,"\n");
    }
    *is_first=0;

    if(f.num==0){
        fprintf(g,"0");
    }
        else if(f.num==f.den){
            fprintf(g,"1");
        }
    else{
        fprintf(g,"%d/%d",f.num,f.den);
    }
}

int get_state_index(int state_val,int *states,int *num_states){
    for(int i=0;i<*num_states;i++)
        if(states[i]==state_val)return i;
    states[*num_states]=state_val;
    (*num_states)++;
    return (*num_states)-1;
}

void task4(FILE *f,FILE *g){
    int N,K;
    double delta,p_start,p_target;

    fscanf(f,"%d",&N);
    fscanf(f,"%lf",&delta);
    fscanf(f,"%d",&K);
    fscanf(f,"%lf",&p_start);
    fscanf(f,"%lf",&p_target);

    int start_state_val=(int)(p_start/delta);
    int target_state_val=(int)(p_target/delta);

    int states[200];
    int num_states=0;

    int price_states[200];

    for(int i=0;i<N;i++){
        double price;
        fscanf(f,"%lf",&price);
        int state_val=(int)(price/delta);
        price_states[i]=get_state_index(state_val,states,&num_states);
    }
}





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
