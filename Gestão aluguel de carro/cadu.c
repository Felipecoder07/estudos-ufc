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

            printf("Insira o valor da diaria: ");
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

void listar_automoveis(){
    automovel carro;
    FILE *arquivo = fopen("automoveis.txt", "r");
    if (arquivo == NULL) {
        printf("NÃ£o existe arquivo com automoveis cadastrados.\n");
        getch();
        return;
    }else{
        printf("\n      *** DADOS DOS VEICULOS ***\n\n");
        printf("=====================================\n");  
        while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
            printf("Marca: %s\n", carro.Marca);
            printf("Modelo: %s\n", carro.Modelo);
            printf("Cor: %s\n", carro.Cor);
            printf("Cilindrada: %d\n", carro.Cilindrada);
            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
            printf("Matricula: %s\n", carro.Matricula);
            printf("Valor diario: %.2f\n", carro.Valor_dia);
            printf("=====================================\n");    
        }
    }
    fclose(arquivo);
    printf("\n");
    printf("Aperte qualquer tecla para voltar ao menu...");
    getch();
}

void pesquisar_automoveis(){
    automovel carro;
    char pesquisa[100];
    int opcao;
    FILE *arquivo = fopen("automoveis.txt", "r");
    if (arquivo == NULL) {
        printf("NÃ£o existe arquivo com automoveis cadastrados.\n");
        getch();
        return;
    }else{
        do{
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
            fflush(stdin);

            switch(opcao){
                case 1:
                    //marca
                    printf("Digite a marca: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);

                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n"); 
                    int encontrado = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if(strcmp(pesquisa, carro.Marca) == 0){
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado++;
                        }
                    }
                    if(encontrado == 0){
                        printf("Nao temos nenhum veiculo dessa marca.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;
                
                case 2:
                    //modelo
                    printf("Digite a modelo: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);

                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n"); 
                    int encontrado_modelo = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if(strcmp(pesquisa, carro.Modelo) == 0){
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_modelo++;
                        }
                    }
                    if(encontrado_modelo == 0){
                        printf("Nao temos nenhum veiculo desse modelo.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;
                
                case 3:
                    //cor
                    printf("Digite a cor: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);

                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n"); 
                    int encontrado_cor = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if(strcmp(pesquisa, carro.Cor) == 0){
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_cor++;
                        }
                    }
                    if(encontrado_cor == 0){
                        printf("Nao temos nenhum veiculo dessa cor.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;
/*
                case 4:
                    //cilindrada
                    printf("Digite a cilindrada: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);

                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n"); 
                    int encontrado_cilindrada = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if(pesquisa == carro.Cilindrada){
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_cilindrada++;
                        }
                    }
                    if(encontrado_cilindrada == 0){
                        printf("Nao temos nenhum veiculo dessa marca.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;

                case 5:
                    //ano
                    printf("Digite o ano: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);

                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n"); 
                    int encontrado_ano = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if(pesquisa == carro.Ano_de_aquisicao){
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_ano++;
                        }
                    }
                    if(encontrado_ano == 0){
                        printf("Nao temos nenhum veiculo dessa marca.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;

                case 6:
                    //valor
                    printf("Digite o valor: ");
                    fgets(pesquisa, 100, stdin);
                    pesquisa[strcspn(pesquisa, "\n")] = '\0';
                    strupr(pesquisa);

                    rewind(arquivo);

                    printf("Filtrando veiculos com valor ate %s:", pesquisa);
                    printf("\n         *** AUTOMOVEIS ***\n");
                    printf("=====================================\n"); 
                    int encontrado_valor = 0; 
                    while (fread(&carro, sizeof(automovel), 1, arquivo) == 1) {
                        if(pesquisa <= carro.Valor_dia){
                            printf("Marca: %s\n", carro.Marca);
                            printf("Modelo: %s\n", carro.Modelo);
                            printf("Cor: %s\n", carro.Cor);
                            printf("Cilindrada: %d\n", carro.Cilindrada);
                            printf("Ano de aquisicao: %d\n", carro.Ano_de_aquisicao);
                            printf("Matricula: %s\n", carro.Matricula);
                            printf("Valor diario: %.2f\n", carro.Valor_dia);
                            printf("=====================================\n");
                            encontrado_valor++;
                        }
                    }
                    if(encontrado_valor == 0){
                        printf("Nao temos nenhum veiculo dessa marca.\n");
                        printf("=====================================\n");
                    }
                    getch();
                break;
*/
                case 7:
                    printf("Aperte qualquer tecla para voltar ao menu...");
                break;

                default:
                    printf("Opcao invalida!\n");
                    getch();
                break;
            }
        }while(opcao != 7);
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
                        printf("7 - Listar automoveis\n");
                        printf("8 - Listar clientes\n");
                        printf("9 - Pesquisar clientes\n");
                        printf("10 - Voltar ao menu inicial\n");

                        printf("\nEscolha uma opcao: ");
                        scanf("%d", &opcao);

                        switch(opcao){
                            case 1:
                                cadastrar_automovel();
                            break;
                            
                            case 2:
                                printf("Ainda nao fiz\n");
                                getch();
                            break;
                            
                            case 3:
                                remover_automovel();
                            break;

                            case 4: //cadastrar cliente
                                cadastrar_cliente();
                            break;

                            case 5: //alterar
                                printf("Ainda nao fiz\n");
                                getch();
                            break;

                            case 6: //remover
                                remover_cliente();
                            break;
                            
                            case 7:
                                listar_automoveis();
                            break;

                            case 8: //listar clientes
                                listar_clientes();
                            break;

                            case 9: //pesquisar clientes
                                pesquisar_clientes();
                            break;
                            
                            case 10:
                                printf("Aperte qualquer tecla para voltar ao menu inicial...");
                                getch();
                            break;
                            
                            default:
                                printf("Opcao invalida!\n");
                                getch();
                            break;
                        }

                    }while(opcao != 9);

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