#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct para automóveis
typedef struct automovel {
    char Marca[50];
    char Modelo[50];
    char Cor[20];
    int Cilindrada;
    int Matricula;
    int Ano_de_aquisicao;
    float Valor_dia;
    struct automovel *prox;
    struct automovel *ant;
} automoveis;

automoveis *inicio_automoveis = NULL;
automoveis *fim_automoveis = NULL;
int tam = 0;

// Struct para clientes
typedef struct cliente {
    char Nome[50];
    char Endereco[50];
    char Habilitacao[20];
    struct cliente *prox;
    struct cliente *ant;
} clientes;

clientes *inicio_clientes = NULL;
clientes *fim_clientes = NULL;
int cliente = 0;

#include <stdio.h>

void menu_usuario(int *opcao) {
    printf("\n");
    printf(" =================================\n");
    printf(" |           USUARIO             |\n");
    printf(" =================================\n");
    printf(" | [1] ADMINISTRADOR             |\n");
    printf(" | [2] CLIENTE                   |\n");
    printf(" | [0] SAIR                      |\n");
    printf(" =================================\n");
    printf(" Escolha uma opcao: ");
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
            printf("SENHA INCORRETA \n");
            return;
        }
    }
    menu_adm(opcao);   // login feito, sai do loop e abre menu adm
}

void menu_adm(int *opcao) {
    printf("\n");
    printf(" =====================================\n");
    printf(" |        SEJA BEM-VINDO             |\n");
    printf(" =====================================\n");
    printf(" | [1] INSERIR AUTOMOVEIS            |\n");
    printf(" | [2] CONSULTAR AUTOMOVEIS          |\n");
    printf(" | [3] EXCLUIR AUTOMOVEIS            |\n");
    printf(" | [0] FECHAR SISTEMA                |\n");
    printf(" =====================================\n");
    printf("   ESCOLHA UMA OPCAO: ");
    scanf("%d", opcao);
    printf("\n");
}

void cadastrar_automoveis() {
    automoveis *novo = malloc(sizeof(automoveis)); // Aloca memória para o novo nó.

    while (getchar() != '\n');  // Limpar o buffer de entrada
    printf("Insira a marca do carro: ");
    fgets(novo->Marca, 50, stdin);
    novo->Marca[strcspn(novo->Marca, "\n")] = '\0';  // Remove o '\n'

    printf("Insira o modelo do carro: ");
    fgets(novo->Modelo, 50, stdin);
    novo->Modelo[strcspn(novo->Modelo, "\n")] = '\0';

    printf("Insira a cor do carro: ");
    fgets(novo->Cor, 20, stdin);
    novo->Cor[strcspn(novo->Cor, "\n")] = '\0';

    printf("Insira as cilindradas: ");
    scanf("%d", &novo->Cilindrada);

    printf("Insira o ano de aquisicao: ");
    scanf("%d", &novo->Ano_de_aquisicao);

    printf("Insira a matricula do carro: ");
    scanf("%d", &novo->Matricula);

    printf("Insira o valor da diaria: ");
    scanf("%f", &novo->Valor_dia);

    novo->prox = NULL; 

    if (inicio_automoveis == NULL) {
        inicio_automoveis = novo;
        fim_automoveis = novo;
        novo->ant = NULL;
    } else {
        fim_automoveis->prox = novo;
        novo->ant = fim_automoveis;
        fim_automoveis = novo;
    }
    tam++;
}

void imprimir_dados_carro() {
    automoveis *atual = inicio_automoveis;
    if (atual == NULL) {
        printf("Nenhum automóvel cadastrado.\n");
        return;
    }

    while (atual != NULL) {
        printf("\n *** DADOS DO VEICULO ***\n");
        printf("Marca: %s\n", atual->Marca);
        printf("Modelo: %s\n", atual->Modelo);
        printf("Cor: %s\n", atual->Cor);
        printf("Cilindrada: %d\n", atual->Cilindrada);
        printf("Ano de aquisicao: %d\n", atual->Ano_de_aquisicao);
        printf("Matricula: %d\n", atual->Matricula);
        printf("Valor da diaria: %.2f\n", atual->Valor_dia);
        atual = atual->prox;  // Vai para o próximo nó
    }
}

void cadastrar_clientes() {
    clientes *novo = malloc(sizeof(clientes)); 

    while (getchar() != '\n');  
    printf("Insira o Nome do Cliente: ");
    fgets(novo->Nome, 50, stdin);
    novo->Nome[strcspn(novo->Nome, "\n")] = '\0';  

    printf("Insira o Endereco do Cliente: ");
    fgets(novo->Endereco, 50, stdin);
    novo->Endereco[strcspn(novo->Endereco, "\n")] = '\0'; 

    printf("Insira a Habilitacao do Cliente: ");
    fgets(novo->Habilitacao, 20, stdin);
    novo->Habilitacao[strcspn(novo->Habilitacao, "\n")] = '\0';

    novo->prox = NULL;  

    if (inicio_clientes == NULL) {
        inicio_clientes = novo;
        fim_clientes = novo;
        novo->ant = NULL;
    } else {
        fim_clientes->prox = novo;
        novo->ant = fim_clientes;
        fim_clientes = novo;
    }
    cliente++;
}

void menu_cliente(int *opcao) {
    printf("\n ********************************* \n");
    printf("           CLIENTE              \n");
    printf("\n ********************************* \n");
    printf("[1] CONSULTAR VEICULOS \n");
    printf("[2] ALUGAR VEICULOS \n");
    printf("[0] SAIR \n");
    scanf("%d", opcao);
    printf("\n");
}

void salvar_clientes() {
    
        FILE *arquivo = fopen("dados_clientes.txt", "w");  
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita \n");
        return;
    }

    clientes *atual = inicio_clientes;

        while (atual != NULL) {
            fprintf(arquivo, "-----------------------------\n");
            fprintf(arquivo, "Nome: %s\n", atual->Nome);
            fprintf(arquivo, "Endereco: %s\n", atual->Endereco);
            fprintf(arquivo, "Habilitacao: %s\n", atual->Habilitacao);
            fprintf(arquivo, "-----------------------------\n");

            atual = atual->prox;
        }

        fclose(arquivo);
}

void salvar_automoveis() {
    FILE *arquivo = fopen("dados_automoveis.txt", "w");  
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita \n");
        return;
    }

    automoveis *atual = inicio_automoveis;  // vai percorrer a lista desde o início
    while (atual != NULL) {
        fprintf(arquivo, "-----------------------------\n");
        fprintf(arquivo, "Marca: %s\n", atual->Marca);
        fprintf(arquivo, "Modelo: %s\n", atual->Modelo);
        fprintf(arquivo, "Cor: %s\n", atual->Cor);
        fprintf(arquivo, "Cilindrada: %d\n", atual->Cilindrada);
        fprintf(arquivo, "Ano de aquisicao: %d\n", atual->Ano_de_aquisicao);
        fprintf(arquivo, "Matricula: %d\n", atual->Matricula);
        fprintf(arquivo, "Valor da diaria: %.2f\n", atual->Valor_dia);
        fprintf(arquivo, "-----------------------------\n");

        atual = atual->prox;
    }

    fclose(arquivo);
}

void excluir_automoveis() {
    int matricula;
    printf("Digite a matricula do automovel que deseja excluir: ");
    scanf("%d", &matricula);

    automoveis *atual = inicio_automoveis;
    while (atual != NULL) {
        if (atual->Matricula == matricula) {
            if (atual->ant != NULL) {
                atual->ant->prox = atual->prox;
            } else {
                inicio_automoveis = atual->prox;
            }
            if (atual->prox != NULL) {
                atual->prox->ant = atual->ant;
            } else {
                fim_automoveis = atual->ant;
            }
            free(atual);
            tam--;
            printf("Automovel excluido com sucesso!\n");
            return;
        }
        atual = atual->prox;
    }
    printf("Automovel nao encontrado.\n");
}


int main() {
    int opcao;
    char login[20], senha[20];

    

    while (opcao != 0){
    menu_usuario(&opcao);
        if (opcao == 1) {
            login_adm(login, senha, &opcao);
            while (opcao != 0) {
                if (opcao == 1) {
                    cadastrar_automoveis();
                    salvar_automoveis();
                } else if (opcao == 2) {
                    imprimir_dados_carro();
                } else if (opcao == 3) {
                    excluir_automoveis();
                    salvar_automoveis();
                }
                menu_adm(&opcao);
            }
        }else if (opcao == 2) {
            cadastrar_clientes();
            salvar_clientes();
            // alugar carro
            // consulta carro
        }
    }
    printf("\nFECHANDO SISTEMA...");
    return 0;
}
