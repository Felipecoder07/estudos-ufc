#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int chave;
    struct no *esq;
    struct no *dir;
} NO;

NO* raiz = NULL;

// Função de busca
NO* buscar(NO *aux, int chave) {
    if (aux == NULL) {
        return NULL;
    } else if (aux->chave == chave) {
        return aux;
    } else if (chave < aux->chave) {
        if (aux->esq != NULL) {
            return buscar(aux->esq, chave);
        } else {
            return aux;
        }
    } else {
        if (aux->dir != NULL) {
            return buscar(aux->dir, chave);
        } else {
            return aux;
        }
    }
}

// Função de adicionar
void adicionar(int chave) {
    NO *novo = malloc(sizeof(NO));
    novo->chave = chave;
    novo->esq = NULL;
    novo->dir = NULL;
    NO *aux = buscar(raiz, chave);

    if (aux == NULL) {
        raiz = novo;
    } else if (aux->chave == chave) {
        printf("Adicao invalida! Chave duplicada!\n");
        free(novo);
    } else { 
        if (chave < aux->chave) {
            aux->esq = novo;
        } else {
            aux->dir = novo;
        }
    }
}

// Funções de percorrer a árvore
void in_ordem(NO* aux) {
    if (aux == NULL) return;
    in_ordem(aux->esq);
    printf("%d ", aux->chave);
    in_ordem(aux->dir);
}

void pre_ordem(NO* aux) {
    if (aux == NULL) return;
    printf("%d ", aux->chave);
    pre_ordem(aux->esq);
    pre_ordem(aux->dir);
}

void pos_ordem(NO* aux) {
    if (aux == NULL) return;
    pos_ordem(aux->esq);
    pos_ordem(aux->dir);
    printf("%d ", aux->chave);
}

// Função de remover
NO* remover(NO* aux, int chave) {
    if (aux == NULL) {
        return NULL;
    }

    
    if (chave < aux->chave) {
        aux->esq = remover(aux->esq, chave);
    } else if (chave > aux->chave) {
        aux->dir = remover(aux->dir, chave);
    } else {
        
        
        
        
        if (aux->esq == NULL && aux->dir == NULL) {
            free(aux);
            return NULL;
        }
        
        
        if (aux->esq == NULL) {
            NO* temp = aux->dir;
            free(aux);
            return temp;
        } else if (aux->dir == NULL) {
            NO* temp = aux->esq;
            free(aux);
            return temp;
        }
        
        
        NO* sub = aux->esq;
        while (sub->dir != NULL) {
            sub = sub->dir;
        }
        aux->chave = sub->chave;
        aux->esq = remover(aux->esq, sub->chave);
    }
    return aux;
}

// Função principal
int main() {
    // Criando uma árvore com pelo menos 15 vértices
    adicionar(50);
    adicionar(30);
    adicionar(70);
    adicionar(20);
    adicionar(40);
    adicionar(60);
    adicionar(80);
    adicionar(10);
    adicionar(25);
    adicionar(35);
    adicionar(45);
    adicionar(55);
    adicionar(65);
    adicionar(75);
    adicionar(85);

    printf("\nArvore em in_ordem antes das remocoes:\n");
    in_ordem(raiz);
    printf("\n");

    // Remover folha (nó 10)
    printf("\nRemovendo o no 10 (folha):\n");
    raiz = remover(raiz, 10);
    printf("Arvore em in_ordem apos remover folha (10):\n");
    in_ordem(raiz);
    printf("\n");

    // Remover nó com 1 filho (nó 25)
    printf("\nRemovendo o no 25 (1 filho):\n");
    raiz = remover(raiz, 25);
    printf("Arvore em in_ordem apos remover no com 1 filho (25):\n");
    in_ordem(raiz);
    printf("\n");

    // Remover nó com 1 filho (nó 45)
    printf("\nRemovendo o no 45 (1 filho):\n");
    raiz = remover(raiz, 45);
    printf("Arvore em in_ordem apos remover no com 1 filho (45):\n");
    in_ordem(raiz);
    printf("\n");

    // Remover nó com 2 filhos (nó 30)
    printf("\nRemovendo o no 30 (2 filhos):\n");
    raiz = remover(raiz, 30);
    printf("Arvore em in_ordem apOs remover nO com 2 filhos (30):\n");
    in_ordem(raiz);
    printf("\n");

    // Remover nó com 2 filhos (nó 70)
    printf("\nRemovendo o no 70 (2 filhos):\n");
    raiz = remover(raiz, 70);
    printf("Arvore em in_ordem após remover no com 2 filhos (70):\n");
    in_ordem(raiz);
    printf("\n");

    return 0;
}
