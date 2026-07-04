#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Estrutura para a pilha
typedef struct {
    int dados[MAX];
    int topo;
} Pilha;

// Inicializa a pilha
void inicializar(Pilha *p) {
    p->topo = -1;
}

// Verifica se a pilha está vazia
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

// Empilha um elemento
void empilhar(Pilha *p, int valor) {
    if (p->topo < MAX - 1) {
        p->dados[++(p->topo)] = valor;
    } else {
        printf("Erro: pilha cheia!\n");
    }
}

// Desempilha um elemento
int desempilhar(Pilha *p) {
    if (!pilhaVazia(p)) {
        return p->dados[(p->topo)--];
    } else {
        printf("Erro: pilha vazia!\n");
        return -1;
    }
}

// Função para realizar operações básicas
int operacao(int a, int b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        default: return 0;
    }
}

// Função para verificar se o caractere é um dígito
int eDigito(char c) {
    return c >= '0' && c <= '9';
}

// Função principal para a calculadora pós-fixada
int calcular(char *expressao) {
    Pilha pilha;
    inicializar(&pilha);
    
    for (int i = 0; expressao[i] != '\0'; i++) {
        if (eDigito(expressao[i])) {
            empilhar(&pilha, expressao[i] - '0');
        } else {
            int b = desempilhar(&pilha);
            int a = desempilhar(&pilha);
            int resultado = operacao(a, b, expressao[i]);
            empilhar(&pilha, resultado);
        }
    }
    
    return desempilhar(&pilha);
}

int main() {
    char expressao[MAX];

    printf("Digite a expressao pos-fixada: ");
    scanf("%s", expressao);

    printf("Resultado: %d\n", calcular(expressao));

    return 0;
}
