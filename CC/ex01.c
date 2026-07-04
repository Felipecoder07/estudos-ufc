#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    char *heroi;
    int num_filmes;
    int dias_descanso;
    struct no *prox;
} NO;

NO *inicio = NULL;
NO *fim = NULL;
int tam = 0;

// Função para adicionar heróis na lista de férias, com inserção ordenada pelo número de filmes
void adicionar(char *heroi, int num_filmes) {
    NO *novo = malloc(sizeof(NO));  // Aloca memória para o novo nó
    novo->heroi = heroi;
    novo->num_filmes = num_filmes;
    novo->dias_descanso = 5 * num_filmes;  // Calcula os dias de descanso (5 dias por filme)
    novo->prox = NULL;

    if (inicio == NULL) {  // Caso 1: lista vazia
        inicio = novo;
        fim = novo;
    } 
    else if (inicio->num_filmes < num_filmes) {  // Caso 2: o novo herói tem mais filmes que o primeiro da lista
        novo->prox = inicio;  // O novo nó se torna o primeiro
        inicio = novo;
    } 
    else {  // Caso 3: inserção ordenada (em algum lugar no meio ou no final)
        NO *atual = inicio;
        
        // Encontra a posição onde o novo nó deve ser inserido
        while (atual->prox != NULL && atual->prox->num_filmes >= num_filmes) {
            atual = atual->prox;  // Avança na lista
        }
        
        novo->prox = atual->prox;  // Insere o novo nó
        atual->prox = novo;
        
        if (novo->prox == NULL) {  // Atualiza o fim se o novo herói for o último
            fim = novo;
        }
    }
    tam++;  // Incrementa o tamanho da lista
}

// Função para remover o herói com mais dias de descanso (primeiro da lista)
char* remover() {
    if (inicio == NULL) {
        printf("Nenhum herói na fila para remover!\n");
        return NULL;  // Lista vazia
    }

    NO *remover = inicio;  // Aponta para o herói que será removido
    char *heroi_removido = remover->heroi;
    inicio = inicio->prox;  // Atualiza o início da lista para o próximo herói
    
    free(remover);  // Libera a memória do nó removido
    tam--;  // Decrementa o tamanho da lista
    
    return heroi_removido;  // Retorna o nome do herói removido
}

int main() {
    // Adiciona heróis à lista de férias
    adicionar("Doutor Estranho", 6);   // 6 filmes -> 30 dias de descanso
    adicionar("Homem Formiga", 2);     // 2 filmes -> 10 dias de descanso
    adicionar("Wanda", 5);             // 5 filmes -> 25 dias de descanso
    adicionar("Homem Aranha", 11);     // 11 filmes -> 55 dias de descanso

    // Remove o herói com mais dias de descanso e imprime o resultado
    printf("Primeiro herói que irá descansar: %s\n", remover());

    return 0;
}
