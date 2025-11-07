#include <stdio.h>
#include <malloc.h>
#include <locale.h>

typedef struct Bank{
    int id;
    float cash;
}Bk;
Bk Bank[] = { {101, 5000},
              {102, 800},
              {103, 14000},
              {104, 1500}};

typedef struct cell{
    int Id;
    char Type;
    float content;
    struct cell *next;
}cell;

typedef struct stack{
    cell *head;
}tstack;

tstack *stack;

void setOnStack(int id, char type,float x, tstack *pi ){
    cell *new = (cell*) malloc(sizeof (cell));
    (*new).content = x;
    (*new).Id =id;
    (*new).Type = type;
    (*new).next = (*pi).head;
    (*pi).head = new;
}

void removeOfStack(tstack *pi){
    cell *aux;
    if((*pi).head == NULL){
        printf("\n Empyt Stack");
    }
    else{
        aux = (*pi).head;
        (*pi).head = (*pi).head->next;
        printf("Removido: %d\n" , (*aux).Id);
        free(aux);
    }
}
void PrintSlack(tstack *pi){
    cell *aux;
    if((*pi).head == NULL){
        printf("\n Empyt Stack");
    }
    else{
        aux = (*pi).head;
        printf("\n┌────────┐\n");
        while(aux != NULL){
            printf("conta:%d\n", (*aux).Id);
            printf("Tipo:%d\n", (*aux).Type);
            printf("Valor %.2f\n", (*aux).content);
            aux = (*aux).next;
        }
        printf("\n┌────────┐\n");
    }
}

void CleanStack(tstack *pi){
    cell *aux;
    if ((*pi).head == NULL)
    {
        printf("\nEmpyt Stack\n");
    }
    else{
        aux = (*pi).head;
        while(aux != NULL){
            (*pi).head = (*pi).head->next;
            free(aux);
            aux = (*pi).head;
        }
    }
}

cell *SearchCell(float x, tstack *pi){
    cell *p;
    p = (*pi).head;
    while(p != NULL && (*p).content !=x){
        p = (*p).next;
    }
    return p;
}

void SubRoutineSet(tstack *s){
    int id;
    char type;
    float value;

    printf("Digite o Id: ");
    scanf("%d" , &id);
    printf("Digite o tipo: ");
    scanf("%c" , &type);
    printf("Digite o valor: ");
    scanf("%f", &value);
    setOnStack(id, type, value,stack);
    printf("\n=== Encaminhar Transação ===\n");
}
void SubRoutineRemove(tstack *pi){
    removeOfStack(pi);
    printf("\n=== Processar Transação ===\n");
}
void SubRoutineCleanStack(tstack *pi){
    printf("\n=== Esvaziar Pilha ===\n");
    if ((*pi).head == NULL)
    {
        printf("\npilha Vazia\n");
    }
    else{
        printf("\nPilha antes de esvaziar: ");
        PrintSlack(pi);
        CleanStack(pi);
        printf("\nPilha após esvaziar: ");
        PrintSlack(pi);
    }
}
void SubRoutine(tstack *pi){
    printf("\n=== Listar Saldo ===\n");
    PrintSlack(pi);
}

int main() {
    setlocale(LC_ALL, "Portuguese");
    stack = (tstack*) malloc(sizeof(tstack));
    int option = 0;

    if (!stack){
        printf("Sem memória disponível!\n");
        exit(1);
    }
    if(stack != NULL)
    {
        /*a pilha inicia-se vazia, portanto seu topo deve ser NULL*/
        stack->head = NULL;
    }
    do{
        printf("\n *** Gerenciador de Transaçes Encadeadas ***\n\n");
        printf("1 - Encaninhar Transaçoes\n");
        printf("2 - Processar Transação\n");
        printf("3 - Imprimir Transação\n");
        printf("4 - Esvaziar Gerenciador\n");
        printf("5 - Listar Saldos\n");
        printf("0 - Fim");
        printf("\n Digite a opção: ");
        scanf("%d", &option);
        switch(option)
        {
            case 1:
                SubRoutineSet(stack);
                break;
            case 2:
                SubRoutineRemove(stack);
                break;
            case 3:
                PrintSlack(stack);
                break;
            case 4:
                SubRoutineCleanStack(stack);
                break;
            case 5:
                SubRoutine(stack);
                break;
            case 0:
                break;
            default:
                printf("Opção inválida");
        }
        if (option == 0)
        {
            break;
        }
    }while(option != 0);
    printf("\n END");
    CleanStack(stack);
    free(stack);
    return 0;
    //
}