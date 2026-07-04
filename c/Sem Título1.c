#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char Marca[50];
    char Modelo[50];
    char Cor[20];
    int Cilindrada;
    int Ano_de_aquisicao;
    int Matricula;
    float Valor_dia;
} automoveis;

typedef struct {
    char Nome[50];
    char Endereco[50];
    char Habilitacao[20];
} clientes;

void menu_usuario(int *opcao) {
    printf("\n ********************************* \n");
    printf("           USUARIO              \n");
    printf("\n ********************************* \n");
    printf("[1] ADMINISTRADOR \n");
    printf("[2] CLIENTE \n");
    printf("[0] FECHAR SISTEMA\n");
    scanf("%d", opcao);
    printf("\n");
}

void login_adm(char login[], char senha[], int *opcao) {
    int login_feito = 0;

    while (!login_feito) {
        printf("DIGITE O USUARIO: ");
        scanf("%s", login);
        printf("DIGITE A SENHA: ");
        scanf("%s", senha);

        if (strcmp(login, "adm") == 0 && strcmp(senha, "123") == 0) {
            printf("LOGIN FEITO \n");
            login_feito = 1;
        } else {
            printf("SENHA INCORRETA CHEFEE \n");
        }
    }
    menu_adm(opcao);  // Após o login bem-sucedido, mostra o menu do administrador
}

void menu_adm(int *opcao) {
    printf("\n\n ********************************* \n");
    printf("           SEJA BEM VINDO              \n");
    printf("*********************************** \n");
    printf(" [1] INSERIR AUTOMOVEIS\n");
    printf(" [2] CONSULTAR AUTOMOVEIS\n");
    printf(" [0] FECHAR SISTEMA\n");
    printf("   ESCOLHA UMA OPCAO           \n");
    scanf("%d", opcao);
}

void inserir_dados_automoveis(automoveis *c) {
    while (getchar() != '\n');  // Limpar o buffer de entrada
    printf("Insira a marca do carro: ");
    fgets(c->Marca, 50, stdin);
    c->Marca[strcspn(c->Marca, "\n")] = '\0';

    printf("Insira o modelo do carro: ");
    fgets(c->Modelo, 50, stdin);
    c->Modelo[strcspn(c->Modelo, "\n")] = '\0';

    printf("Insira a cor do carro: ");
    fgets(c->Cor, 20, stdin);
    c->Cor[strcspn(c->Cor, "\n")] = '\0';

    printf("Insira as cilindradas: ");
    scanf("%d", &c->Cilindrada);

    printf("Insira o ano de aquisicao: ");
    scanf("%d", &c->Ano_de_aquisicao);

    printf("Insira a matricula do carro: ");
    scanf("%d", &c->Matricula);

    printf("Insira o valor da diaria: ");
    scanf("%f", &c->Valor_dia); 
}

void imprimir_dados_carro(automoveis c) {
    printf("\n *** DADOS DO VEICULO ***\n");
    printf(" Marca: %s\n", c.Marca);
    printf(" Modelo: %s\n", c.Modelo);
    printf(" Cor: %s\n", c.Cor);
    printf(" Cilindrada: %d\n", c.Cilindrada);
    printf(" Ano de aquisicao: %d\n", c.Ano_de_aquisicao);
    printf(" Matricula: %d\n", c.Matricula);
    printf(" Valor da diaria: %.2f\n", c.Valor_dia);
}

void ler_arquivo(automoveis *meu_carro) {
    FILE *arquivo = fopen("dados_automoveis.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo. \n");
        return;
    }
    
    // Leitura dos dados em formato legível
    while (fscanf(arquivo, "Marca: %49[^\n]\nModelo: %49[^\n]\nCor: %19[^\n]\nCilindrada: %d\nAno de aquisicao: %d\nMatricula: %d\nValor da diaria: %f\n",
                  meu_carro->Marca, meu_carro->Modelo, meu_carro->Cor, &meu_carro->Cilindrada, 
                  &meu_carro->Ano_de_aquisicao, &meu_carro->Matricula, &meu_carro->Valor_dia) != 7) {
        printf("Erro na leitura dos dados do arquivo.\n");
    }
    fclose(arquivo);
}

void salvar_arquivo(automoveis *meu_carro) {
    FILE *arquivo = fopen("dados_automoveis.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita \n");
        return;
    }

    fprintf(arquivo, "Marca: %s\n", meu_carro->Marca);
    fprintf(arquivo, "Modelo: %s\n", meu_carro->Modelo);
    fprintf(arquivo, "Cor: %s\n", meu_carro->Cor);
    fprintf(arquivo, "Cilindrada: %d\n", meu_carro->Cilindrada);
    fprintf(arquivo, "Ano de aquisicao: %d\n", meu_carro->Ano_de_aquisicao);
    fprintf(arquivo, "Matricula: %d\n", meu_carro->Matricula);
    fprintf(arquivo, "Valor da diaria: %.2f\n", meu_carro->Valor_dia);
    
    fclose(arquivo);
}

int main() {
    int opcao;
    char login[10];
    char senha[10];
    automoveis meu_carro;
    ler_arquivo(&meu_carro);

    while (1) {
        menu_usuario(&opcao);

        switch (opcao) {
            case 1:
                login_adm(login, senha, &opcao);
                switch (opcao) {
                    case 1:
                        inserir_dados_automoveis(&meu_carro);
                        salvar_arquivo(&meu_carro);
                        break;
                    case 2:
                        imprimir_dados_carro(meu_carro);
                        break;
                    case 0:
                        printf("\nFECHANDO SISTEMA!!!\n");
                        return 0;  // Sai do programa
                    default:
                        printf("Opção invalida!!\n");
                        break;
                }
                break;
            case 2:
                printf("Funcionalidade para cliente ainda não implementada.\n");
                break;
            case 0:
                printf("\nFECHANDO SISTEMA!!!\n");
                return 0;  // Sai do programa
            default:
                printf("Escolha uma opção válida.\n");
                break;
        }
    }
    return 0;
}