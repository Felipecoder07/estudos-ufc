#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUTOS 100

typedef struct {
    char codigo[10];
    char nome[50];
    float preco;
    float valor_sugerido;
    int quantidade;
} Produto;

Produto produtos[MAX_PRODUTOS];
int quantidade_produtos = 0;
float total_compra = 0.0;
const char *arquivo_produtos = "produtos.txt";

void menu() {
    printf("\n* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ *\n");
    printf("〡       O que deseja fazer?          〡\n");
    printf("〡 [1] Para consultar produtos        〡\n");
    printf("〡 [2] Para ver o estoque disponivel  〡\n");
    printf("〡 [3] Para fazer compras             〡\n");
    printf("〡 [0] Para sair                      〡\n");
    printf("* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ *\n");
}

void menu_cadastrar() {
    printf("\n*  ↦ Meu Mercado é Show ↤  *\n");
    printf("* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ *\n");
    printf("〡 [1] Cadastrar produtos             〡\n");
    printf("〡 [2] Mostrar produtos cadastrados   〡\n");
    printf("〡 [3] Excluir produtos               〡\n");
    printf("〡 [0] Sair                           〡\n");
    printf("* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ *\n");
}

int verificaProduto(char codigo[]) {
    for (int i = 0; i < quantidade_produtos; i++) {
        if (strcmp(produtos[i].codigo, codigo) == 0) {
            return i;  // Retorna o índice do produto se encontrado
        }
    }
    return -1;  // Retorna -1 se não encontrado
}

void cadastrar_produto() {
    if (quantidade_produtos >= MAX_PRODUTOS) {
        printf("Erro! Limite de produtos atingido.\n");
        return;
    }

    Produto novo_produto;
    
    printf("* Cadastrar dados do produto *\n");
    printf("Digite o código do produto: ");
    scanf("%s", novo_produto.codigo);

    if (verificaProduto(novo_produto.codigo) != -1) {
        printf("Erro! Produto já cadastrado!!\n");
        return;
    }

    printf("Digite o nome do produto: ");
    scanf("%s", novo_produto.nome);

    do {
        printf("Digite o preço do produto: ");
        scanf("%f", &novo_produto.preco);
        if (novo_produto.preco < 0)
            printf("Digite um valor positivo.\n");
    } while (novo_produto.preco < 0);

    do {
        printf("Digite a quantidade em estoque do produto: ");
        scanf("%d", &novo_produto.quantidade);
        if (novo_produto.quantidade < 0)
            printf("Digite um valor positivo.\n");
    } while (novo_produto.quantidade < 0);

    novo_produto.valor_sugerido = novo_produto.preco * 1.3;

    produtos[quantidade_produtos++] = novo_produto;

    FILE *arquivo = fopen(arquivo_produtos, "a");
    if (arquivo != NULL) {
        fprintf(arquivo, "%s/%s/%.2f/%.2f/%d\n", novo_produto.codigo, novo_produto.nome, novo_produto.preco, novo_produto.valor_sugerido, novo_produto.quantidade);
        fclose(arquivo);
    }
}

void mostrarProdutos() {
    printf("Código : Nome : Preço : Valor sugerido : Quantidade\n");
    for (int i = 0; i < quantidade_produtos; i++) {
        printf("%s : %s : %.2f : %.2f : %d\n", produtos[i].codigo, produtos[i].nome, produtos[i].preco, produtos[i].valor_sugerido, produtos[i].quantidade);
    }
}

void excluir_produto() {
    char codigo[10];
    printf("Digite o código do produto a ser excluído: ");
    scanf("%s", codigo);

    int indice = verificaProduto(codigo);
    if (indice != -1) {
        for (int i = indice; i < quantidade_produtos - 1; i++) {
            produtos[i] = produtos[i + 1];
        }
        quantidade_produtos--;

        FILE *arquivo = fopen(arquivo_produtos, "w");
        if (arquivo != NULL) {
            for (int i = 0; i < quantidade_produtos; i++) {
                fprintf(arquivo, "%s/%s/%.2f/%.2f/%d\n", produtos[i].codigo, produtos[i].nome, produtos[i].preco, produtos[i].valor_sugerido, produtos[i].quantidade);
            }
            fclose(arquivo);
        }

        printf("Produto com código %s removido com sucesso!\n", codigo);
    } else {
        printf("Produto com código %s não encontrado.\n", codigo);
    }
}

void carregar_produtos_do_arquivo() {
    FILE *arquivo = fopen(arquivo_produtos, "r");
    if (arquivo != NULL) {
        while (fscanf(arquivo, "%[^/]/%[^/]/%f/%f/%d\n", produtos[quantidade_produtos].codigo, produtos[quantidade_produtos].nome,
                      &produtos[quantidade_produtos].preco, &produtos[quantidade_produtos].valor_sugerido, &produtos[quantidade_produtos].quantidade) != EOF) {
            quantidade_produtos++;
        }
        fclose(arquivo);
    }
}

void fazer_compra() {
    char codigo_produto[10];
    int quantidade_desejada;
    int continuar = 1;

    printf("=== Fazer Compra ===\n");

    while (continuar) {
        mostrarProdutos();
        printf("Digite o código do produto que deseja comprar (ou 0 para finalizar a compra): ");
        scanf("%s", codigo_produto);

        if (strcmp(codigo_produto, "0") == 0) {
            break;
        }

        int indice = verificaProduto(codigo_produto);
        if (indice != -1) {
            printf("Digite a quantidade desejada para o produto %s (disponível: %d): ", produtos[indice].nome, produtos[indice].quantidade);
            scanf("%d", &quantidade_desejada);

            if (quantidade_desejada > 0 && quantidade_desejada <= produtos[indice].quantidade) {
                produtos[indice].quantidade -= quantidade_desejada;
                total_compra += produtos[indice].valor_sugerido * quantidade_desejada;

                printf("Produto adicionado ao carrinho. Total da compra: R$%.2f\n", total_compra);
            } else {
                printf("Quantidade indisponível em estoque.\n");
            }
        } else {
            printf("Produto com código %s não encontrado.\n", codigo_produto);
        }

        printf("Deseja continuar comprando? (1 - Sim, 0 - Não): ");
        scanf("%d", &continuar);
    }

    if (total_compra > 0) {
        printf("Total da compra: R$%.2f\n", total_compra);
        // Implementar função de pagamento
    }
}

int main() {
    carregar_produtos_do_arquivo();

    int opcao;

    while (1) {
        menu();
        printf("Digite uma opção: ");
        scanf("%d", &opcao);

        if (opcao == 0) {
            printf("Obrigado por comprar no Meu Mercado é Show!\n");
            break;
        } else if (opcao == 1) {
            int sub_opcao;
            menu_cadastrar();
            printf("Digite uma opção: ");
            scanf("%d", &sub_opcao);

            if (sub_opcao == 1) {
                cadastrar_produto();
            } else if (sub_opcao == 2) {
                mostrarProdutos();
            } else if (sub_opcao == 3) {
                excluir_produto();
            }
        } else if (opcao == 2) {
            mostrarProdutos();
        } else if (opcao == 3) {
            fazer_compra();
        } else {
            printf("Digite uma opção válida, por gentileza!\n");
        }
    }

    return 0;
}
