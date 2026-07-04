#include <stdio.h>

typedef struct Aluno {
    char nome[50];
    int matricula;
    float nota_teoria;
    float nota_ordenacao;
    float nota_pratica;
} Aluno;

void cad_aluno(Aluno *A1) {
    printf("Digite o nome do aluno: ");
    scanf("%s", A1->nome);

    printf("Digite a matricula do aluno: ");
    scanf("%d", &A1->matricula);

    printf("Digite a nota da avaliacao teorica: ");
    scanf("%f", &A1->nota_teoria);

    printf("Digite a nota do trabalho de ordenacao: ");
    scanf("%f", &A1->nota_ordenacao);

    printf("Digite a nota dos exercicios praticos: ");
    scanf("%f", &A1->nota_pratica);
}

void verific_aprovacao(Aluno aluno) {
    float media = (aluno.nota_teoria + aluno.nota_ordenacao + aluno.nota_pratica) / 3.0;

    printf("\nAluno: %s\n", aluno.nome);
    printf("Matricula: %d\n", aluno.matricula);
    printf("Media: %.2f\n", media);

    if (media >= 7.0) {
        printf("Situação: Aprovado\n");
    } else if (media < 7.0 && media >= 4.0) {
        printf("Situação: Final\n");
    } else {
        printf("Situação: Reprovado\n");
    }
}

void cria_tad_produto() {
    typedef struct Produto {
        char nome_produt[50];
        int codigo_produt;
        float valor_produt;
        int dia;
        int mes;
        int ano;
    } produto;
    
    produto P1;
    int dia_atual = 10;

    printf("Digite o nome do produto: \n");
    scanf("%s", P1.nome_produt);

    printf("Digite o codigo do produto: \n");
    scanf("%d", &P1.codigo_produt);

    printf("Digite o valor do produto: \n");
    scanf("%f", &P1.valor_produt);

    printf("Dia: \n");
    scanf("%d", &P1.dia);

    printf("mes: \n");
    scanf("%d", &P1.mes);

    printf("Ano: \n");
    scanf("%d", &P1.ano);

    if (P1.ano > 2024 || (P1.ano == 2024 && P1.mes > 3) || (P1.ano == 2024 && P1.mes == 3 && P1.dia > dia_atual)) {
        float produt_desconto = P1.valor_produt * 0.8;
        printf("O produto %s está dentro da validade, o valor com desconto fica R$ %.2f \n", P1.nome_produt, produt_desconto);
    } else {
        printf("O produto %s está fora da validade!!\n", P1.nome_produt);
    }
}


int main() {
    int opcao;
    Aluno aluno;

    do {
        printf("\nMenu:\n");
        printf("1. Exercicio do Aluno\n");
        printf("2. Exercicio do Produto\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cad_aluno(&aluno);
                verific_aprovacao(aluno);
                break;
            case 2:
                cria_tad_produto();
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}

