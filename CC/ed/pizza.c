#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5

typedef struct {
    char recheio[20];
    char tamanho;
    char cliente[30];
    float valor;
} Pizza;

typedef struct {
    Pizza pedidos[MAX];
    int inicio, fim;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
}

int filaCheia(Fila *f) {
    return (f->fim + 1) % MAX == f->inicio;
}

int filaVazia(Fila *f) {
    return f->inicio == f->fim;
}

void adicionarPedido(Fila *f, char *recheio, char tamanho, char *cliente, float valor) {
    if (!filaCheia(f)) {
        strcpy(f->pedidos[f->fim].recheio, recheio);
        f->pedidos[f->fim].tamanho = tamanho;
        strcpy(f->pedidos[f->fim].cliente, cliente);
        f->pedidos[f->fim].valor = valor;
        f->fim = (f->fim + 1) % MAX;
    } else {
        printf("Fila cheia! Não é possível adicionar mais pedidos.\n");
    }
}

void removerPedido(Fila *f) {
    if (!filaVazia(f)) {
        printf("Preparando pizza para %s...\n", f->pedidos[f->inicio].cliente);
        f->inicio = (f->inicio + 1) % MAX;
    } else {
        printf("Nenhum pedido na fila!\n");
    }
}

int main() {
    Fila fila;
    inicializarFila(&fila);

    int numPedidos, i;
    char recheio[20], tamanho, cliente[30];
    float valor;

    printf("Quantos pedidos deseja adicionar? ");
    scanf("%d", &numPedidos);

    for (i = 0; i < numPedidos; i++) {
        printf("\nPedido %d:\n", i + 1);
        printf("Recheio: ");
        scanf("%s", recheio);
        printf("Tamanho (P/M/G): ");
        scanf(" %c", &tamanho);
        printf("Nome do cliente: ");
        scanf("%s", cliente);
        printf("Valor: ");
        scanf("%f", &valor);

        adicionarPedido(&fila, recheio, tamanho, cliente, valor);
    }

    printf("\nPreparando os pedidos...\n");
    while (!filaVazia(&fila)) {
        removerPedido(&fila);
    }

    return 0;
}
