#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

typedef struct {
    char Marca[50];
    char Modelo[50];
    char Cor[20];
    int Cilindrada;
    int Ano_de_aquisicao;
    char Matricula[50];
    float Valor_dia;
    int Aluguel;
} automovel;

typedef struct {
    char login[30];
    char senha[30];
}Adm; Adm adm[1];

typedef struct {
    char nome[100];
    char endereco[100];
    char cnh[20];
}cliente;

typedef struct {
    char MatriculaCarro[50];
    char CNHCliente[20];
    char DataInicio[11];
    char DataFim[11];   
    double ValorTotal;
} aluguel;

void cabecalho(){
    system("cls");
    printf("=====================================\n");
    printf("SEJA BEM-VINDO(A) A RENT CAR Ltda.\n");
    printf("=====================================\n");
}

void cadastrar_automovel(){
    FILE * arquivo;
    FILE * arquivo2;
    automovel carro, carroLeitura;
    char resposta;

    arquivo = fopen("automoveis.txt", "a");
    if(arquivo == NULL){
        printf("Deu erro, chefe");
        return;
    }else{
        do{
            fflush(stdin);
            printf("Insira a marca do carro: ");
            fgets(carro.Marca, 50, stdin);
            carro.Marca[strcspn(carro.Marca, "\n")] = '\0';  // Remove o '\n' deixado pela peste do fgets
            strupr(carro.Marca);

            printf("Insira o modelo do carro: ");
            fgets(carro.Modelo, 50, stdin);
            carro.Modelo[strcspn(carro.Modelo, "\n")] = '\0';
            strupr(carro.Modelo);

            printf("Insira a cor do carro: ");
            fgets(carro.Cor, 20, stdin);
            carro.Cor[strcspn(carro.Cor, "\n")] = '\0';
            strupr(carro.Cor);

            printf("Insira as cilindradas: ");
            scanf("%d", (&carro.Cilindrada));
            getchar();

            printf("Insira o ano de aquisicao: ");
            scanf("%d", (&carro.Ano_de_aquisicao));
            getchar();

            printf("Insira a matricula do carro: ");
            fgets(carro.Matricula, 50, stdin);
            carro.Matricula[strcspn(carro.Matricula, "\n")] = '\0';
            strupr(carro.Matricula);

            arquivo2 = fopen("automoveis.txt", "r");
            if(arquivo2 == NULL){
                printf("Erro ao abrir aqui.");
            }else{
                while(fread(&carroLeitura, sizeof(automovel), 1, arquivo2) == 1){
                    if(strcmp(carro.Matricula, carroLeitura.Matricula) == 0){
                        printf("Matricula ja existente! Cadastre novamente com outra matricula.\n");
                        getch();
                        return;
                    }
                }
            }
            fclose(arquivo2);

            carro.Aluguel = 0; 
            
            printf("\nInsira o valor da diaria: ");
            scanf("%f", (&carro.Valor_dia)); 
            getchar();

            fwrite(&carro, sizeof(automovel), 1, arquivo);

            printf("\nDeseja cadastrar mais um automovel? (s/n)");
            resposta = getch();
            printf("\n");
        }while(resposta == 's');
    }
    fclose(arquivo);
}

void cadastrar_cliente(){
    FILE * arquivo_cliente;
    FILE * arquivo_cliente2;
    cliente pessoa, pessoaLeitura;
    char resposta_c;

    arquivo_cliente = fopen("clientes.txt", "a");
    if(arquivo_cliente == NULL){
        printf("Deu erro, chefe");
        return;
    }else{
        do{
            fflush(stdin);
            printf("\nInsira o nome do cliente: ");
            fgets(pessoa.nome, sizeof(pessoa.nome), stdin);
            pessoa.nome[strcspn(pessoa.nome, "\n")] = '\0';  // Remove o '\n' deixado pela peste do fgets
            strupr(pessoa.nome);

            printf("Insira o endereco do cliente: ");
            fgets(pessoa.endereco, sizeof(pessoa.endereco), stdin);
            pessoa.endereco[strcspn(pessoa.endereco, "\n")] = '\0';
            strupr(pessoa.endereco);

            printf("Insira o numero da CNH: ");
            fgets(pessoa.cnh, sizeof(pessoa.cnh), stdin);
            pessoa.cnh[strcspn(pessoa.cnh, "\n")] = '\0';
            strupr(pessoa.cnh);
            //getchar();
            
            arquivo_cliente2 = fopen("clientes.txt", "r");
            if(arquivo_cliente2 == NULL){
                printf("Erro ao abrir aqui.");
            }else{
                while(fread(&pessoaLeitura, sizeof(cliente), 1, arquivo_cliente2) == 1){
                    if(strcmp(pessoa.cnh, pessoaLeitura.cnh) == 0){
                        printf("Numero de CNH ja existente! Cadastre novamente com outra CNH.\n");
                        getch();
                        return;
                    }
                }
            }
            fclose(arquivo_cliente2);

            fwrite(&pessoa, sizeof(cliente), 1, arquivo_cliente);

            printf("\nDeseja cadastrar mais um cliente? (s/n)");
            resposta_c = getch();
            printf("\n");
        }while(resposta_c == 's');
    }
    fclose(arquivo_cliente);
}

// FunÃ§Ã£o para calcular a diferenÃ§a em dias entre duas datas
int calcular_dias(char* dataInicio, char* dataFim) {
    int dia1, mes1, ano1;
    int dia2, mes2, ano2;

    // Extraindo os componentes da data
    sscanf(dataInicio, "%d/%d/%d", &dia1, &mes1, &ano1);
    sscanf(dataFim, "%d/%d/%d", &dia2, &mes2, &ano2);

    // Calculando o total de dias de cada data
    int totalDias1 = ano1 * 365 + mes1 * 30 + dia1; // AproximaÃ§Ã£o, considerando meses de 30 dias
    int totalDias2 = ano2 * 365 + mes2 * 30 + dia2; // AproximaÃ§Ã£o

    return totalDias2 - totalDias1; // Retorna a diferenÃ§a em dias
}

void registrar_aluguel() {
    automovel carro;
    cliente clienteEncontrado;
    aluguel novoAluguel;
    char matricula[50], cnh[20];
    int carroDisponivel = 0, clienteCadastrado = 0;

    // Solicitar matrÃ­cula do carro
    fflush(stdin);
    printf("Insira a matrÃ­cula do carro: ");
    fgets(matricula, sizeof(matricula), stdin);
    matricula[strcspn(matricula, "\n")] = 0;

    // Carregar todos os carros do arquivo
    FILE *arquivoCarros = fopen("automoveis.txt", "r");
    if (!arquivoCarros) {
        printf("Erro ao abrir o arquivo de automÃ³veis!\n");
        getch();
        return;
    }

    // Array temporÃ¡rio para armazenar todos os carros
    automovel carros[100]; // Ajustar o tamanho conforme necessÃ¡rio
    int numCarros = 0;

    while (fread(&carro, sizeof(automovel), 1, arquivoCarros) == 1) {
        carros[numCarros++] = carro;
    }
    fclose(arquivoCarros);

    // Verificar se o carro estÃ¡ disponÃ­vel
    for (int i = 0; i < numCarros; i++) {
        if (strcmp(carros[i].Matricula, matricula) == 0) {
            if (carros[i].Aluguel == 0) {
                carroDisponivel = 1;
                carros[i].Aluguel = 1; // Marcar como alugado
                carro = carros[i];     // Copiar o carro para a variÃ¡vel principal
            }
            break;
        }
    }

    if (!carroDisponivel) {
        printf("O carro com matrÃ­cula %s nÃ£o estÃ¡ disponÃ­vel para aluguel.\n", matricula);
        getch();
        return;
    }

    // Solicitar CNH do cliente
    fflush(stdin);
    printf("Insira a CNH do cliente: ");
    fgets(cnh, sizeof(cnh), stdin);
    cnh[strcspn(cnh, "\n")] = 0;

    // Verificar se o cliente estÃ¡ cadastrado
    FILE *arquivoClientes = fopen("clientes.txt", "r");
    if (!arquivoClientes) {
        printf("Erro ao abrir o arquivo de clientes!\n");
        getch();
        return;
    }

    while (fread(&clienteEncontrado, sizeof(cliente), 1, arquivoClientes) == 1) {
        if (strcmp(clienteEncontrado.cnh, cnh) == 0) {
            clienteCadastrado = 1;
            break;
        }
    }
    fclose(arquivoClientes);

    if (!clienteCadastrado) {
        printf("Cliente com CNH %s nÃ£o encontrado.\n", cnh);
        getch();
        return;
    }

    // Registrar o aluguel
    fflush(stdin);
    printf("Insira a data de inÃ­cio (dd/mm/yyyy): ");
    fgets(novoAluguel.DataInicio, sizeof(novoAluguel.DataInicio), stdin);
    novoAluguel.DataInicio[strcspn(novoAluguel.DataInicio, "\n")] = 0;

    fflush(stdin);
    printf("Insira a data de fim (dd/mm/yyyy): ");
    fgets(novoAluguel.DataFim, sizeof(novoAluguel.DataFim), stdin);
    novoAluguel.DataFim[strcspn(novoAluguel.DataFim, "\n")] = 0;

    // Calcular o valor total do aluguel
    int diasAluguel = calcular_dias(novoAluguel.DataInicio, novoAluguel.DataFim);
    
    if (diasAluguel <= 0) {
        printf("Data de fim deve ser maior que a data de inÃ­cio.\n");
        getch();
        return;
    }

    novoAluguel.ValorTotal = diasAluguel * carro.Valor_dia;
    strcpy(novoAluguel.MatriculaCarro, matricula);
    strcpy(novoAluguel.CNHCliente, cnh);

    // Mostrar o valor total ao cliente
    printf("O valor total do aluguel Ã©: R$ %.2f\n", novoAluguel.ValorTotal);
    
    // Perguntar se o cliente deseja registrar o aluguel
    char resposta;
    fflush(stdin);
    printf("Deseja registrar o aluguel? (s/n): ");
    resposta = getchar();

    if (resposta == 's' || resposta == 'S') {
        // Salvar o aluguel
        FILE *arquivoAlugueis = fopen("aluguels.txt", "a");
        if (arquivoAlugueis) {
            fwrite(&novoAluguel, sizeof(aluguel), 1, arquivoAlugueis);
            fclose(arquivoAlugueis);
            printf("Aluguel registrado com sucesso!\n");
            getch();
        } else {
            printf("Erro ao abrir o arquivo de aluguÃ©is!\n");
            getch();
        }

        // Atualizar o arquivo de carros
        arquivoCarros = fopen("automoveis.txt", "w");
        if (arquivoCarros) {
            fwrite(carros, sizeof(automovel), numCarros, arquivoCarros); // Reescreve todos os carros
            fclose(arquivoCarros);
            printf("Status do carro atualizado com sucesso!\n");
            getch();
        } else {
            printf("Erro ao abrir o arquivo de automÃ³veis para escrita!\n");
        }
    } else {
        printf("Aluguel nÃ£o registrado.\n");
        getch();
    }
}

float obter_valor_diaria(char* matricula) {
    automovel carro;
    FILE *arquivoCarros = fopen("automoveis.txt", "r");
    if (arquivoCarros) {
        while (fread(&carro, sizeof(automovel), 1, arquivoCarros) == 1) {
            if (strcmp(carro.Matricula, matricula) == 0) {
                fclose(arquivoCarros);
                return carro.Valor_dia;
            }
        }
        fclose(arquivoCarros);
    } else {
        printf("Erro ao abrir o arquivo de automÃ³veis!\n");
    }
    return -1; // Retorna -1 se nÃ£o encontrar o carro
}

void alterar_aluguel() {
    aluguel aluguelEncontrado;
    aluguel alugueis[100]; // Para armazenar todos os aluguÃ©is temporariamente
    int numAlugueis = 0;
    char matricula[50];
    int encontrado = 0;

    // Solicitar matrÃ­cula do carro para identificar o aluguel
    fflush(stdin);
    printf("Insira a matrÃ­cula do carro para encontrar o aluguel: ");
    fgets(matricula, sizeof(matricula), stdin);
    matricula[strcspn(matricula, "\n")] = 0; // Remover o '\n'

    // Carregar todos os aluguÃ©is do arquivo para a memÃ³ria
    FILE *arquivoAlugueis = fopen("aluguels.txt", "r");
    if (!arquivoAlugueis) {
        printf("Erro ao abrir o arquivo de aluguÃ©is!\n");
        return;
    }

    while (fread(&aluguelEncontrado, sizeof(aluguel), 1, arquivoAlugueis) == 1) {
        alugueis[numAlugueis++] = aluguelEncontrado; // Armazenar os aluguÃ©is na memÃ³ria
        if (strcmp(aluguelEncontrado.MatriculaCarro, matricula) == 0) {
            encontrado = 1;
        }
    }
    fclose(arquivoAlugueis);

    if (!encontrado) {
        printf("Aluguel com a matrÃ­cula %s nÃ£o encontrado.\n", matricula);
        getch();
        return;
    }

    // Mostrar opÃ§Ãµes para o usuÃ¡rio alterar os campos
    printf("Aluguel encontrado. O que deseja alterar?\n");
    printf("1. Data de inicio\n");
    printf("2. Data de fim\n");
    printf("3. CNH do cliente\n");
    printf("4. Matricula do carro\n");
    printf("Escolha uma opcao: ");
    
    int opcao;
    scanf("%d", &opcao);
    getchar(); // Consumir o '\n' deixado pelo scanf

    // Encontrar o aluguel correspondente no array
    for (int i = 0; i < numAlugueis; i++) {
        if (strcmp(alugueis[i].MatriculaCarro, matricula) == 0) {
            switch (opcao) {
                case 1: // Alterar data de inÃ­cio
                    fflush(stdin);
                    printf("Insira a nova data de inÃ­cio (dd/mm/yyyy): ");
                    fgets(alugueis[i].DataInicio, sizeof(alugueis[i].DataInicio), stdin);
                    alugueis[i].DataInicio[strcspn(alugueis[i].DataInicio, "\n")] = 0;
                    break;
                case 2: // Alterar data de fim
                    fflush(stdin);
                    printf("Insira a nova data de fim (dd/mm/yyyy): ");
                    fgets(alugueis[i].DataFim, sizeof(alugueis[i].DataFim), stdin);
                    alugueis[i].DataFim[strcspn(alugueis[i].DataFim, "\n")] = 0;
                    break;
                case 3: // Alterar CNH do cliente
                    fflush(stdin);
                    printf("Insira a nova CNH do cliente: ");
                    fgets(alugueis[i].CNHCliente, sizeof(alugueis[i].CNHCliente), stdin);
                    alugueis[i].CNHCliente[strcspn(alugueis[i].CNHCliente, "\n")] = 0;
                    break;
                case 4: // Alterar matrÃ­cula do carro
                    fflush(stdin);
                    printf("Insira a nova matrÃ­cula do carro: ");
                    fgets(alugueis[i].MatriculaCarro, sizeof(alugueis[i].MatriculaCarro), stdin);
                    alugueis[i].MatriculaCarro[strcspn(alugueis[i].MatriculaCarro, "\n")] = 0;
                    break;
                default:
                    printf("OpÃ§Ã£o invÃ¡lida!\n");
                    return;
            }

            // Recalcular o valor total com base nas novas datas e o valor da diÃ¡ria do carro
            int diasAluguel = calcular_dias(alugueis[i].DataInicio, alugueis[i].DataFim);
            float valorDiaria = obter_valor_diaria(alugueis[i].MatriculaCarro);

            if (valorDiaria == -1) {
                printf("Erro ao calcular o valor total. Carro nÃ£o encontrado.\n");
                getch();
                return;
            }

            alugueis[i].ValorTotal = diasAluguel * valorDiaria;
            printf("Novo valor total calculado: R$ %.2f\n", alugueis[i].ValorTotal);
            break;
        }
    }

    // Reescrever todos os aluguÃ©is no arquivo, incluindo o atualizado
    arquivoAlugueis = fopen("aluguels.txt", "w"); // Abrir em modo de escrita para sobrescrever
    if (!arquivoAlugueis) {
        printf("Erro ao abrir o arquivo de aluguÃ©is!\n");
        return;
    }

    for (int i = 0; i < numAlugueis; i++) {
        fwrite(&alugueis[i], sizeof(aluguel), 1, arquivoAlugueis);
    }

    fclose(arquivoAlugueis);

    printf("Aluguel alterado com sucesso!\n");
    getch();
}


void atualizar_status_carro(char* matricula, int status) {
    automovel carro;
    FILE *arquivoCarros = fopen("automoveis.txt", "r+b");
    if (!arquivoCarros) {
        printf("Erro ao abrir o arquivo de automÃ³veis!\n");
        return;
    }

    while (fread(&carro, sizeof(automovel), 1, arquivoCarros) == 1) {
        if (strcmp(carro.Matricula, matricula) == 0) {
            // Atualizar o status do carro
            carro.Aluguel = status;
            fseek(arquivoCarros, -sizeof(automovel), SEEK_CUR);
            fwrite(&carro, sizeof(automovel), 1, arquivoCarros);
            break;
        }
    }
    fclose(arquivoCarros);
}

// FunÃ§Ã£o para remover um aluguel
void remover_aluguel() {
    aluguel aluguelEncontrado;
    aluguel alugueis[100]; // Para armazenar todos os aluguÃ©is temporariamente
    int numAlugueis = 0;
    char matricula[50];
    int encontrado = 0;

    // Solicitar matrÃ­cula do carro para identificar o aluguel
    fflush(stdin);
    printf("Insira a matrÃ­cula do carro para remover o aluguel: ");
    fgets(matricula, sizeof(matricula), stdin);
    matricula[strcspn(matricula, "\n")] = 0; // Remover o '\n'

    // Carregar todos os aluguÃ©is do arquivo para a memÃ³ria
    FILE *arquivoAlugueis = fopen("aluguels.txt", "r");
    if (!arquivoAlugueis) {
        printf("Erro ao abrir o arquivo de aluguÃ©is!\n");
        return;
    }

    while (fread(&aluguelEncontrado, sizeof(aluguel), 1, arquivoAlugueis) == 1) {
        if (strcmp(aluguelEncontrado.MatriculaCarro, matricula) != 0) {
            alugueis[numAlugueis++] = aluguelEncontrado; // Armazena apenas os aluguÃ©is nÃ£o removidos
        } else {
            encontrado = 1;
        }
    }
    fclose(arquivoAlugueis);

    if (!encontrado) {
        printf("Aluguel com a matrÃ­cula %s nÃ£o encontrado.\n", matricula);
        getch();
        return;
    }

    // Reescrever todos os aluguÃ©is restantes no arquivo, sem o removido
    arquivoAlugueis = fopen("aluguels.txt", "w"); // Abrir em modo de escrita para sobrescrever
    if (!arquivoAlugueis) {
        printf("Erro ao abrir o arquivo de aluguÃ©is!\n");
        return;
    }

    for (int i = 0; i < numAlugueis; i++) {
        fwrite(&alugueis[i], sizeof(aluguel), 1, arquivoAlugueis);
    }
    fclose(arquivoAlugueis);

    // Atualizar o status do carro para disponÃ­vel
    atualizar_status_carro(matricula, 0);

    printf("Aluguel removido com sucesso e o carro estÃ¡ disponÃ­vel novamente!\n");
    getch();
}


void alterar_automovel() {
    FILE *arquivo;
    FILE *arquivo_temp;
    automovel carroLeitura;
    char matricula[50], matriculaTemp[50];
    int opcao, encontrado = 0;

    // Abrindo o arquivo original para leitura
    arquivo = fopen("automoveis.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    // Abrindo um arquivo temporÃ¡rio para escrita
    arquivo_temp = fopen("temp.txt", "w");
    if (arquivo_temp == NULL) {
        printf("Erro ao criar arquivo temporÃ¡rio!\n");
        fclose(arquivo);
        return;
    }

    // Solicitar a matrÃ­cula do carro a ser alterado
    fflush(stdin);
    printf("Insira a matricula do carro que deseja alterar: ");
    fgets(matricula, 50, stdin);
    matricula[strcspn(matricula, "\n")] = '\0'; // Remover o '\n'

    // Ler cada carro do arquivo
    while (fread(&carroLeitura, sizeof(automovel), 1, arquivo) == 1) {
        // Verifica se a matrÃ­cula corresponde Ã  que o usuÃ¡rio deseja alterar
        if (strcmp(carroLeitura.Matricula, matricula) == 0) {
            encontrado = 1;

            // Menu para selecionar qual campo alterar
            do {
                printf("\nCarro encontrado! O que deseja alterar?\n");
                printf("1 - Marca\n");
                printf("2 - Modelo\n");
                printf("3 - Cor\n");
                printf("4 - Cilindrada\n");
                printf("5 - Ano de aquisiÃ§Ã£o\n");
                printf("6 - MatrÃ­cula\n");
                printf("7 - Valor da diÃ¡ria\n");
                printf("8 - SituaÃ§Ã£o de aluguel\n");
                printf("9 - Sair\n");
                printf("Escolha uma opÃ§Ã£o: ");
                scanf("%d", &opcao);
                getchar(); // Limpar o buffer do teclado

                switch (opcao) {
                    case 1:
                        printf("Nova marca: ");
                        fgets(carroLeitura.Marca, 50, stdin);
                        carroLeitura.Marca[strcspn(carroLeitura.Marca, "\n")] = '\0';
                        strupr(carroLeitura.Marca);
                        break;
                    case 2:
                        printf("Novo modelo: ");
                        fgets(carroLeitura.Modelo, 50, stdin);
                        carroLeitura.Modelo[strcspn(carroLeitura.Modelo, "\n")] = '\0';
                        strupr(carroLeitura.Modelo);
                        break;
                    case 3:
                        printf("Nova cor: ");
                        fgets(carroLeitura.Cor, 20, stdin);
                        carroLeitura.Cor[strcspn(carroLeitura.Cor, "\n")] = '\0';
                        strupr(carroLeitura.Cor);
                        break;
                    case 4:
                        printf("Nova cilindrada: ");
                        scanf("%d", &carroLeitura.Cilindrada);
                        getchar();
                        break;
                    case 5:
                        printf("Novo ano de aquisiÃ§Ã£o: ");
                        scanf("%d", &carroLeitura.Ano_de_aquisicao);
                        getchar();
                        break;
                    case 6:
                        printf("Nova matrÃ­cula: ");
                        fgets(matriculaTemp, 50, stdin);
                        matriculaTemp[strcspn(matriculaTemp, "\n")] = '\0';
                        strupr(matriculaTemp);

                        // Verifica se a nova matrÃ­cula jÃ¡ existe
                        FILE *arquivoVerificacao;
                        int matriculaExistente = 0;
                        arquivoVerificacao = fopen("automoveis.txt", "r");
                        if (arquivoVerificacao != NULL) {
                            while (fread(&carroLeitura, sizeof(automovel), 1, arquivoVerificacao) == 1) {
                                if (strcmp(matriculaTemp, carroLeitura.Matricula) == 0) {
                                    matriculaExistente = 1;
                                    break;
                                }
                            }
                            fclose(arquivoVerificacao);
                        }
                        
                        if (matriculaExistente) {
                            printf("MatrÃ­cula jÃ¡ existente! NÃ£o foi possÃ­vel alterar.\n");
                        } else {
                            strcpy(carroLeitura.Matricula, matriculaTemp);
                        }
                        break;
                    case 7:
                        printf("Novo valor da diÃ¡ria: ");
                        scanf("%f", &carroLeitura.Valor_dia);
                        getchar();
                        break;
                    case 8:
                        {
                            char alugado;
                            printf("O carro estÃ¡ alugado? (s/n): ");
                            alugado = getch();
                            if (alugado == 's' || alugado == 'S') {
                            carroLeitura.Aluguel = 1; // Alugado
                            } else {
                            carroLeitura.Aluguel = 0; // NÃ£o alugado
                            }
                        }
                        break;
                    case 9:
                        printf("Saindo do menu de alteraÃ§Ã£o.\n");
                        break;
                    default:
                        printf("OpÃ§Ã£o invÃ¡lida! Tente novamente.\n");
                }
            } while (opcao != 9);

            // Escreve o carro (alterado) no arquivo temporÃ¡rio
            fwrite(&carroLeitura, sizeof(automovel), 1, arquivo_temp);
        } else {
            // Escreve o carro nÃ£o alterado no arquivo temporÃ¡rio
            fwrite(&carroLeitura, sizeof(automovel), 1, arquivo_temp);
        }
    }

    // Fechar os arquivos
    fclose(arquivo);
    fclose(arquivo_temp);

    // Se encontrado, renomear o arquivo temporÃ¡rio para o original
    if (encontrado) {
        remove("automoveis.txt"); // Deleta o arquivo original
        rename("temp.txt", "automoveis.txt"); // Renomeia o arquivo temporÃ¡rio para o original
        printf("Dados do carro alterados com sucesso!\n");
    } else {
        printf("Carro com matrÃ­cula %s nÃ£o encontrado!\n", matricula);
        remove("temp.txt"); // Remove o arquivo temporÃ¡rio se o carro nÃ£o foi encontrado
    }
}

void alterar_cliente() {
    FILE *arquivo_cliente;
    FILE *arquivo_cliente_temp;
    cliente pessoaLeitura;
    char cnh[20];
    int opcao, encontrado = 0;

    // Abrindo o arquivo original para leitura
    arquivo_cliente = fopen("clientes.txt", "r");
    if (arquivo_cliente == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    // Abrindo um arquivo temporÃ¡rio para escrita
    arquivo_cliente_temp = fopen("temp_clientes.txt", "w");
    if (arquivo_cliente_temp == NULL) {
        printf("Erro ao criar arquivo temporÃ¡rio!\n");
        fclose(arquivo_cliente);
        return;
    }

    // Solicitar o nÃºmero da CNH do cliente a ser alterado
    fflush(stdin);
    printf("Insira o numero da CNH do cliente que deseja alterar: ");
    fgets(cnh, sizeof(cnh), stdin);
    cnh[strcspn(cnh, "\n")] = '\0'; // Remover o '\n'

    // Ler cada cliente do arquivo
    while (fread(&pessoaLeitura, sizeof(cliente), 1, arquivo_cliente) == 1) {
        // Verifica se a CNH corresponde Ã  que o usuÃ¡rio deseja alterar
        if (strcmp(pessoaLeitura.cnh, cnh) == 0) {
            encontrado = 1;

            // Menu para selecionar qual campo alterar
            do {
                printf("\nCliente encontrado! O que deseja alterar?\n");
                printf("1 - Nome\n");
                printf("2 - EndereÃ§o\n");
                printf("3 - NÃºmero da CNH\n");
                printf("4 - Sair\n");
                printf("Escolha uma opÃ§Ã£o: ");
                scanf("%d", &opcao);
                getchar(); // Limpar o buffer do teclado

                switch (opcao) {
                    case 1:
                        printf("Novo nome: ");
                        fgets(pessoaLeitura.nome, sizeof(pessoaLeitura.nome), stdin);
                        pessoaLeitura.nome[strcspn(pessoaLeitura.nome, "\n")] = '\0';
                        strupr(pessoaLeitura.nome);
                        break;
                    case 2:
                        printf("Novo endereÃ§o: ");
                        fgets(pessoaLeitura.endereco, sizeof(pessoaLeitura.endereco), stdin);
                        pessoaLeitura.endereco[strcspn(pessoaLeitura.endereco, "\n")] = '\0';
                        strupr(pessoaLeitura.endereco);
                        break;
                    case 3:
                        printf("Novo nÃºmero da CNH: ");
                        fgets(pessoaLeitura.cnh, sizeof(pessoaLeitura.cnh), stdin);
                        pessoaLeitura.cnh[strcspn(pessoaLeitura.cnh, "\n")] = '\0';
                        strupr(pessoaLeitura.cnh);
                        break;
                    case 4:
                        printf("Saindo do menu de alteraÃ§Ã£o.\n");
                        break;
                    default:
                        printf("OpÃ§Ã£o invÃ¡lida! Tente novamente.\n");
                }
            } while (opcao != 4);

            // Escreve o cliente (alterado) no arquivo temporÃ¡rio
            fwrite(&pessoaLeitura, sizeof(cliente), 1, arquivo_cliente_temp);
        } else {
            // Escreve o cliente nÃ£o alterado no arquivo temporÃ¡rio
            fwrite(&pessoaLeitura, sizeof(cliente), 1, arquivo_cliente_temp);
        }
    }

    // Fechar os arquivos
    fclose(arquivo_cliente);
    fclose(arquivo_cliente_temp);

    // Se encontrado, renomear o arquivo temporÃ¡rio para o original
    if (encontrado) {
        remove("clientes.txt"); // Deleta o arquivo original
        rename("temp_clientes.txt", "clientes.txt"); // Renomeia o arquivo temporÃ¡rio para o original
        printf("Dados do cliente alterados com sucesso!\n");
    } else {
        printf("Cliente com CNH %s nÃ£o encontrado!\n", cnh);
        remove("temp_clientes.txt"); // Remove o arquivo temporÃ¡rio se o cliente nÃ£o foi encontrado
    }
}

void listar_automoveis() {
    automovel carro;
    FILE *arquivo = fopen("automoveis.txt", "r");
    if (arquivo == NULL) {
        printf("NÃ£o existe arquivo com automoveis cadastrados.\n");
        getch();
        return;
    }

    int opcao;
    printf("\nEscolha uma opÃ§Ã£o:\n");
    printf("1 - Listar todos os carros\n");
    printf("2 - Listar apenas carros alugados\n");
    printf("3 - Listar apenas carros disponÃ­veis\n");
    printf("Escolha uma opÃ§Ã£o: ");
    scanf("%d", &opcao);
    getchar(); // Limpar o buffer do teclado

    printf("\n      *** DADOS DOS VEICULOS ***\n\n");
    printf("=====================================\n");  
    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
        // Verifica a opÃ§Ã£o escolhida pelo usuÃ¡rio
        if ((opcao == 1) || (opcao == 2 && carro.Aluguel) || (opcao == 3 && !carro.Aluguel)) {
            printf("Marca: %s\n", carro.Marca);
            printf("Modelo: %s\n", carro.Modelo);
            printf("Cor: %s\n", carro.Cor);
            printf("Cilindrada: %d\n", carro.Cilindrada);
            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
            printf("Matricula: %s\n", carro.Matricula);
            if (carro.Aluguel) {
                printf("SituaÃ§Ã£o de aluguel: Alugado\n");
            } else {
                printf("SituaÃ§Ã£o de aluguel: DisponÃ­vel\n");
            }
            printf("Valor diario: %.2f\n", carro.Valor_dia);
            printf("=====================================\n");
        }
    }

    fclose(arquivo);
    printf("\nAperte qualquer tecla para voltar ao menu...");
    getch();
}


void pesquisar_automoveis() {
    automovel carro;
    char pesquisa[100];
    int opcao;
    FILE *arquivo = fopen("automoveis.txt", "r");
    if (arquivo == NULL) {
        printf("NÃ£o existe arquivo com automoveis cadastrados.\n");
        getch();
        return;
    } else {
        do {
            cabecalho();
            printf("Filtrar pesquisa por: \n");
            printf("1 - Marca\n");
            printf("2 - Modelo\n");
            printf("3 - Cor\n");
            printf("4 - Cilindrada\n");
            printf("5 - Ano de aquisicao\n");
            printf("6 - Valor diario\n");
            printf("7 - Voltar ao menu\n");

            printf("\nEscolha uma opcao: ");
            scanf("%d", &opcao);
            fflush(stdin); // Limpa o buffer do teclado

            // DeclaraÃ§Ãµes de variÃ¡veis movidas para o inÃ­cio
            int encontrado = 0; 
            int encontrado_modelo = 0; 
            int encontrado_cor = 0; 
            int encontrado_cilindrada = 0; 
            int encontrado_ano = 0; 
            int encontrado_valor = 0; 
            int cilindrada;
            int ano;
            float valor;

            switch (opcao) {
                case 1:
                    // Marca
                    printf("Digite a marca: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);
                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n");
                    encontrado = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if (strcmp(pesquisa, carro.Marca) == 0) {
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            // SituaÃ§Ã£o de aluguel
                            if (carro.Aluguel) {
                                printf("SituaÃ§Ã£o de aluguel: Alugado\n");
                            } else {
                                printf("SituaÃ§Ã£o de aluguel: DisponÃ­vel\n");
                            }
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado++;
                        }
                    }
                    if (encontrado == 0) {
                        printf("Nao temos nenhum veiculo dessa marca.\n");
                        printf("=====================================\n");
                    }
                    getch();
                    break;

                case 2:
                    // Modelo
                    printf("Digite o modelo: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);
                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n");
                    encontrado_modelo = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if (strcmp(pesquisa, carro.Modelo) == 0) {
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            // SituaÃ§Ã£o de aluguel
                            if (carro.Aluguel) {
                                printf("SituaÃ§Ã£o de aluguel: Alugado\n");
                            } else {
                                printf("SituaÃ§Ã£o de aluguel: DisponÃ­vel\n");
                            }
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_modelo++;
                        }
                    }
                    if (encontrado_modelo == 0) {
                        printf("Nao temos nenhum veiculo desse modelo.\n");
                        printf("=====================================\n");
                    }
                    getch();
                    break;

                case 3:
                    // Cor
                    printf("Digite a cor: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);
                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n");
                    encontrado_cor = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if (strcmp(pesquisa, carro.Cor) == 0) {
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            // SituaÃ§Ã£o de aluguel
                            if (carro.Aluguel) {
                                printf("SituaÃ§Ã£o de aluguel: Alugado\n");
                            } else {
                                printf("SituaÃ§Ã£o de aluguel: DisponÃ­vel\n");
                            }
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_cor++;
                        }
                    }
                    if (encontrado_cor == 0) {
                        printf("Nao temos nenhum veiculo dessa cor.\n");
                        printf("=====================================\n");
                    }
                    getch();
                    break;

                case 4:
                    // Cilindrada
                    printf("Digite a cilindrada: ");
                    scanf("%d", &cilindrada);
                    fflush(stdin); // Limpa o buffer do teclado

                    rewind(arquivo);
                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n");
                    encontrado_cilindrada = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if (cilindrada == carro.Cilindrada) {
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            // SituaÃ§Ã£o de aluguel
                            if (carro.Aluguel) {
                                printf("SituaÃ§Ã£o de aluguel: Alugado\n");
                            } else {
                                printf("SituaÃ§Ã£o de aluguel: DisponÃ­vel\n");
                            }
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_cilindrada++;
                        }
                    }
                    if (encontrado_cilindrada == 0) {
                        printf("Nao temos nenhum veiculo com essa cilindrada.\n");
                        printf("=====================================\n");
                    }
                    getch();
                    break;

                case 5:
                    // Ano de aquisiÃ§Ã£o
                    printf("Digite o ano: ");
                    scanf("%d", &ano);
                    fflush(stdin); // Limpa o buffer do teclado

                    rewind(arquivo);
                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n");
                    encontrado_ano = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if (ano == carro.Ano_de_aquisicao) {
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            // SituaÃ§Ã£o de aluguel
                            if (carro.Aluguel) {
                                printf("SituaÃ§Ã£o de aluguel: Alugado\n");
                            } else {
                                printf("SituaÃ§Ã£o de aluguel: DisponÃ­vel\n");
                            }
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_ano++;
                        }
                    }
                    if (encontrado_ano == 0) {
                        printf("Nao temos nenhum veiculo desse ano.\n");
                        printf("=====================================\n");
                    }
                    getch();
                    break;

                case 6:
                    // Valor diÃ¡rio
                    printf("Digite o valor: ");
                    scanf("%f", &valor);
                    fflush(stdin); // Limpa o buffer do teclado

                    rewind(arquivo);
                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n");
                    encontrado_valor = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if (carro.Valor_dia <= valor) {
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            // SituaÃ§Ã£o de aluguel
                            if (carro.Aluguel) {
                                printf("SituaÃ§Ã£o de aluguel: Alugado\n");
                            } else {
                                printf("SituaÃ§Ã£o de aluguel: DisponÃ­vel\n");
                            }
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_valor++;
                        }
                    }
                    if (encontrado_valor == 0) {
                        printf("Nao temos nenhum veiculo com valor ate %.2f.\n", valor);
                        printf("=====================================\n");
                    }
                    getch();
                    break;

                case 7:
                    printf("Aperte qualquer tecla para voltar ao menu...");
                    break;

                default:
                    printf("Opcao invalida!\n");
                    getch();
                    break;
            }
        } while (opcao != 7);
    }
    fclose(arquivo);
}



void pesquisar_clientes(){
    cliente pessoa;
    char pesquisa[100];
    int opcao;
    FILE *arquivo_cliente = fopen("clientes.txt", "r");
    if (arquivo_cliente == NULL) {
        printf("NÃ£o existe arquivo com clientes cadastrados.\n");
        getch();
        return;
    }else{
        do{
            cabecalho();
            printf("Filtrar pesquisa por: \n");
            printf("1 - Nome\n");
            printf("2 - Endereco\n");
            printf("3 - Numero da CNH\n");
            printf("4 - Voltar ao menu\n");

            printf("\nEscolha uma opcao: ");
            scanf("%d", &opcao);
            fflush(stdin);

            switch(opcao){
                case 1:
                    //nome
                    printf("Digite o nome do cliente: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo_cliente);

                    printf("\n         *** CLIENTES ***\n");
                    printf("=====================================\n"); 
                    int encontrado = 0; 
                    while (fread(&pessoa, sizeof(cliente), 1, arquivo_cliente) == 1) {
                        if(strcmp(pesquisa, pessoa.nome) == 0){
                            printf("Nome: %s\n", pessoa.nome);
                            printf("Endereco: %s\n", pessoa.endereco);
                            printf("Numero da CNH: %s\n", pessoa.cnh);
                            printf("=====================================\n");
                            encontrado++;
                        }
                    }
                    if(encontrado == 0){
                        printf("Nao existe cliente cadastrado com esse nome.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;
                
                case 2:
                    //modelo
                    printf("Digite o endereco do cliente: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo_cliente);

                    printf("\n         *** CLIENTES ***\n");
                    printf("=====================================\n"); 
                    int encontrado_endereco = 0; 
                    while (fread(&pessoa, sizeof(cliente), 1, arquivo_cliente) == 1) {
                        if(strcmp(pesquisa, pessoa.endereco) == 0){
                            printf("Nome: %s\n", pessoa.nome);
                            printf("Endereco: %s\n", pessoa.endereco);
                            printf("Numero da CNH: %s\n", pessoa.cnh);
                            printf("=====================================\n");
                            encontrado_endereco++;
                        }
                    }
                    if(encontrado_endereco == 0){
                        printf("Nao existe cliente cadastrado com esse endereco.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;
                
                case 3:
                    //cor
                    printf("Digite o numero da CNH do cliente: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo_cliente);

                    printf("\n         *** CLIENTES ***\n");
                    printf("=====================================\n"); 
                    int encontrado_cnh = 0; 
                    while (fread(&pessoa, sizeof(cliente), 1, arquivo_cliente) == 1) {
                        if(strcmp(pesquisa, pessoa.cnh) == 0){
                            printf("Nome: %s\n", pessoa.nome);
                            printf("Endereco: %s\n", pessoa.endereco);
                            printf("Numero da CNH: %s\n", pessoa.cnh);
                            printf("=====================================\n");
                            encontrado_cnh++;
                        }
                    }
                    if(encontrado_cnh == 0){
                        printf("Nao existe cliente cadastrado com essa CNH.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;

                case 4:
                    printf("Aperte qualquer tecla para voltar ao menu...");
                    getch();
                break;

                default:
                    printf("Opcao invalida!\n");
                    getch();
                break;
            }
        }while(opcao != 4);
    }
    fclose(arquivo_cliente);
}


void listar_clientes(){
    cliente pessoa;
    FILE *arquivo_cliente = fopen("clientes.txt", "r");
    if (arquivo_cliente == NULL) {
        printf("NÃ£o existe arquivo com clientes cadastrados.\n");
        getch();
        return;
    }else{
        printf("\n      *** DADOS DOS CLIENTES ***\n\n");
        printf("=====================================\n");  
        while (fread(&pessoa, sizeof(cliente), 1, arquivo_cliente) == 1) {
            printf("Nome: %s\n", pessoa.nome);
            printf("Endereco: %s\n", pessoa.endereco);
            printf("Numero da CNH: %s\n", pessoa.cnh);
            printf("=====================================\n");    
        }
    }
    fclose(arquivo_cliente);
    printf("\n");
    printf("Aperte qualquer tecla para voltar ao menu...");
    getch();
}

void remover_cliente(){
    FILE * arquivoOriginal_cliente;
    FILE * arquivoTemp_cliente;
    cliente pessoa;
    char n_carta[20];

    arquivoOriginal_cliente = fopen("clientes.txt", "r");
    arquivoTemp_cliente = fopen("clientesTemp.txt", "w");

    if(arquivoOriginal_cliente == NULL || arquivoTemp_cliente == NULL){
        printf("Errozinho aqui");
    }else{
        fflush(stdin);
        printf("Digite o numero da cnh do cliente que deseja excluir: ");
        fgets(n_carta, sizeof(n_carta), stdin);
        n_carta[strcspn(n_carta, "\n")] = '\0';

        while(fread(&pessoa, sizeof(cliente), 1, arquivoOriginal_cliente) == 1){
            if(strcmp(n_carta, pessoa.cnh) != 0){
                fwrite(&pessoa, sizeof(cliente), 1, arquivoTemp_cliente);
            }
        }
    }
    fclose(arquivoOriginal_cliente);
    fclose(arquivoTemp_cliente);
    remove("clientes.txt");
    rename("clientesTemp.txt", "clientes.txt");
    printf("Cliente excluido do sistema!\n");
    getch();
}

void remover_automovel(){
    FILE * arquivoOriginal;
    FILE * arquivoTemp;
    automovel carro;
    char matricula[50];

    arquivoOriginal = fopen("automoveis.txt", "r");
    arquivoTemp = fopen("automoveisTemp.txt", "w");

    if(arquivoOriginal == NULL || arquivoTemp == NULL){
        printf("Errozinho aqui");
    }else{
        fflush(stdin);
        printf("Digite a matricula do automovel que deseja excluir: ");
        fgets(matricula, sizeof(matricula), stdin);
        matricula[strcspn(matricula, "\n")] = '\0';

        while(fread(&carro, sizeof(automovel), 1, arquivoOriginal) == 1){
            if(strcmp(matricula, carro.Matricula) != 0){
                fwrite(&carro, sizeof(automovel), 1, arquivoTemp);
            }
        }
    }
    fclose(arquivoOriginal);
    fclose(arquivoTemp);
    remove("automoveis.txt");
    rename("automoveisTemp.txt", "automoveis.txt");
    printf("Automovel excluido!\n");
    getch();
}

void menu_inicial(){ //basicamente isso aqui Ã© a main sÃ³ que numa funÃ§Ã£o separada
    int opcao, opcao_c;
    char login[30];
    char senha[30];
    do{
        cabecalho();
        printf("1 - Administrador\n");
        printf("2 - Cliente\n");
        printf("3 - Sair\n");

        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao){
            case 1:
                strcpy(adm[0].login, "adm");
                strcpy(adm[0].senha, "123");

                printf("\nDigite o login: ");
                fgets(login, sizeof(login), stdin);
                login[strcspn(login, "\n")] = '\0';
                printf("\nDigite a senha: ");
                fgets(senha, sizeof(senha), stdin);
                senha[strcspn(senha, "\n")] = '\0';

                if((strcmp(login, adm[0].login) == 0) && (strcmp(senha, adm[0].senha) == 0)){
                    printf("\nUsuario logado com sucesso!\n");
                    printf("Aperte qualquer tecla para continuar...");
                    getch();

                    do{
                        cabecalho();
                        printf("1 - Cadastrar automoveis\n");
                        printf("2 - Alterar informacoes de automoveis\n");
                        printf("3 - Excluir automoveis\n");
                        printf("4 - Cadastrar clientes\n");
                        printf("5 - Alterar informacoes de clientes\n");
                        printf("6 - Excluir clientes\n");
                        printf("7 - Registrar aluguel\n");
                        printf("8 - Alterar informacoes de aluguel\n");
                        printf("9 - Excluir aluguel\n");
                        printf("10 - Listar automoveis\n");
                        printf("11 - Listar clientes\n");
                        printf("12 - Pesquisar clientes\n");
                        printf("13 - Voltar ao menu inicial\n");

                        printf("\nEscolha uma opcao: ");
                        scanf("%d", &opcao);

                        switch(opcao){
                            case 1:
                                cadastrar_automovel();
                            break;
                            
                            case 2:
                                alterar_automovel();
                            break;
                            
                            case 3:
                                remover_automovel();
                            break;

                            case 4:
                                cadastrar_cliente();
                            break;

                            case 5:
                                alterar_cliente();
                            break;

                            case 6:
                                remover_cliente();
                            break;

                            case 7:
                                registrar_aluguel();
                            break;

                            case 8:
                                alterar_aluguel();
                            break;

                            case 9:
                                remover_aluguel();
                            break;
                            
                            case 10:
                                listar_automoveis();
                            break;

                            case 11:
                                listar_clientes();
                            break;

                            case 12:
                                pesquisar_clientes();
                            break;
                            
                            case 13:
                                printf("Aperte qualquer tecla para voltar ao menu inicial...");
                                getch();
                            break;
                            
                            default:
                                printf("Opcao invalida!\n");
                                getch();
                            break;
                        }

                    }while(opcao != 13);

                }else{
                    printf("\nLogin e/ou senha invalidos.\n");
                    printf("Aperte qualquer tecla para tentar novamente...");
                    getch();
                }
            break;
            
            case 2: //cliente
                do{
                    cabecalho();
                    printf("1 - Listar automoveis\n");
                    printf("2 - Pesquisar automoveis\n");
                    printf("3 - Voltar ao menu inicial\n");

                    printf("\nEscolha uma opcao: ");
                    scanf("%d", &opcao_c);

                    switch(opcao_c){
                        case 1:
                            listar_automoveis();
                        break;
                        
                        case 2:
                            pesquisar_automoveis();
                            getch();
                        break;
                        
                        case 3:
                            printf("Aperte qualquer tecla para voltar ao menu inicial...");
                            getch();
                        break;

                        default:
                            printf("Opcao invalida!\n");
                            getch();
                        break;
                    }

                }while(opcao_c != 3);
            break;

            case 3:
                printf("Finalizando sistema...\n");
                printf("Volte sempre!\n");
            break;

            default:
                printf("Opcao invalida!\n");
                getch();
            break;
        }
    }while(opcao != 3);
}

int main(){
    menu_inicial();
    return 0;
}