#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no{

    int valor;
    struct no*prox;
    struct no*ant;
} no;

int tam = 0;
no*inicio = NULL;
no*fim = NULL;

void adicionar(int valor, int pos){


 if(pos>= 0 && pos <= tam){
    no*novo = malloc(sizeof(no));
    novo->valor = valor;
    novo->prox = NULL;
    novo->ant = NULL;

        if(inicio == NULL){
            inicio = novo;
            fim = novo;
        }
        else if(pos == 0){
            novo->prox = inicio;
            inicio->ant = novo;
            inicio = novo;
            
        }
        else if(pos == tam){
                fim->prox = novo;
                novo->ant = fim;
                fim = novo;

        }
        else{
            no*aux = inicio;
            int i;
            for(i = 0; i<pos; i++){
                aux = aux->prox;
            }novo->prox = aux;
             novo->ant = aux->ant;
             aux->ant->prox = novo;
             aux->ant = novo;
        }
        tam++;
    }
}


void remover(int pos){
    int retorno = -1;
    if(pos>= 0 && pos<tam){

        if(pos == 0){
            no*lixo = inicio;
            retorno = inicio->valor;
            inicio = inicio->prox;
            inicio->ant = NULL;
            free(lixo);
        
        }
        else if(pos == tam-1){
            no *lixo = fim;
            retorno = fim->valor;
            fim = fim->ant;
            fim->prox = NULL;
            free(lixo);
        }
        else{
            no *aux = inicio;
            for(int i = 0; i < pos; i++){
                aux = aux->prox;
            }retorno = aux->valor;
             aux->prox->ant = aux->ant;
             aux->ant->prox = aux->prox;
             free(aux);
            
        }
    tam--;  
    }
    return retorno;
}

void imprimir(){
    no *aux = inicio;
    while(aux!=NULL){
        printf("%d->", aux->valor);
        aux = aux->prox;
    }
    printf("NULL");
}


void soma(){

int soma = 0;
no *aux = inicio;
int i;
for(i = 0; i < tam; i++){
    if(aux->valor%2 == 0){
        soma += aux->valor;
    }
    aux = aux->prox;
}printf("\n%d", soma);

}



int main(){

  adicionar(10,0);
  adicionar(21,1);
  adicionar(31,2);
  adicionar(40,3);
remover(1);
imprimir();
//soma();
    return 0;
}