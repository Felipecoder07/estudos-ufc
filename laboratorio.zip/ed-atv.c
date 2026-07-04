#include<stdio.h>
#include<stdlib.h>

typedef struct no{
    int valor;
    struct no * prox;
}NO;

NO * inicio = NULL;
int tam = 0;


void add(int valor, int pos){
    if(pos >= 0 && pos <= tam){ //posicao valida
        //cria o no e seto valores
        NO * novo = malloc(sizeof(NO));
        novo->valor = valor;
        novo->prox = NULL;

        if(inicio == NULL){ //lista vazia!
            inicio = novo;
        }else if (pos == 0){
            //no inicio!
            novo->prox = inicio;
            inicio = novo;
        }else if(pos == tam){
            //no final!
            NO * aux = inicio;
            while(aux->prox != NULL){
                aux = aux->prox;
            }
            aux->prox = novo;
        }else{
            //"meio"
            NO * aux = inicio;
            for (int i = 0; i< pos -1; i++){
                aux = aux->prox;
            }
            novo->prox = aux->prox;
            aux->prox = novo;
        }
        tam++;
    }else{ //posicao nao eh valida
        printf("Nao eh possivel adicionar, posicao invalida!\n :'()");
    }
}


int remover(int pos){
   if(pos >= 0 && pos < tam){ //posicao valida
        int valor;
        if(pos == 0){
            NO * lixo = inicio;
            inicio = inicio->prox;
            valor = lixo->valor;
            free(lixo);
            tam--;
        }else{
            NO * aux = inicio;
            for (int i = 0; i< pos - 1; i++){
                aux = aux->prox;
            }
            NO * lixo = aux->prox;
            aux->prox = lixo->prox;
            valor = lixo->valor;
            free(lixo);
            tam--;
        }
        return valor;
   }else{
     printf("Nao eh possivel remover, posicao invalida!\n :'()");
     return -1;
   }
}

void imprimir(){
    NO * aux = inicio;
    while(aux != NULL){
        printf("%d\n", aux->valor);
        aux = aux->prox;
    }
}

int main(){
    add(19, 0); //lista vazia
    add(10, 0); //add no inicio
    add(5, 0);  //add no inicio
    add(7, 3);  //add no fim
    add(2, 3);  //add no meio

    printf("valor removido= %d\n", remover(0));
    imprimir();

    return 0;
}
