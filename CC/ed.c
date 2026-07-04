#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no{

    int valor;
    struct no*prox;

} no;

int tam = 0;
no*inicio = NULL;
no*fim = NULL;

void add(int valor, int pos){


    if(pos >= 0 && pos <=tam){
        no *novo = malloc(sizeof(no));
        novo->valor = valor;
        novo->prox = NULL;
        
        if(inicio == NULL){
            inicio = novo;
            fim = novo;

        }
        else if(pos == 0){
            novo->prox = inicio;
            inicio = novo;
        }
        else if(pos == tam){
            fim->prox = novo;
            fim = novo;
        }
        else{
            no*aux = inicio;
            int i;
            for(i = 0; i< tam; i++){
                aux = aux->prox;
            novo->prox = aux->prox;
            aux->prox = novo;

            }
        }
    } tam++;
}

void excluir(int pos){

    if(pos >= 0 && pos <= tam){
        no *lixo;
        int ret;

        if(pos == NULL){
            printf("não existe nó para ser removido");
        }
        else if(pos == 0){
            inicio = lixo;
        }
        else{
            no *aux;
            aux = inicio;
            int i;
            for(i = 0; i < tam; i++){
                aux = aux->prox;
            }aux->prox = lixo;
             aux = aux->prox->prox;
        }
        ret = lixo->valor;
        tam--;
        free(lixo);
        return ret;

    }



}


void imprimir(){
    no *aux = inicio;
    while(aux!=NULL){
        printf("%d->", aux->valor);
        aux = aux->prox;
    }
    printf("NULL");
}

int main(){


    add(19, 0); //lista vazia
    add(10, 1); //add no inicio
    add(7, 2);  //add no fim
    add(2, 3);  //add no meio
    excluir(0);
    imprimir();

    return 0;
}