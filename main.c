#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>
#include <windows.h>

typedef struct {
    int ID;
    char Nome[30];
    char CEP[10];
    char Ruaenumero[100];
    char Cidade[50];
    char Estado[3];
    char CPF[15]; 
    char Cargo[50];
    float Salario;
    char DataAdmissao[11];
} Funcionario; 

const char *ObterCaminhoArquivo(void) {
    static char caminho[MAX_PATH];
    char *ultimaBarra;

    if (GetModuleFileNameA(NULL, caminho, sizeof(caminho)) == 0) {
        return "funcionarios.dat";
    }

    ultimaBarra = strrchr(caminho, '\\');
    if (ultimaBarra == NULL) {
        return "funcionarios.dat";
    }

    strcpy(ultimaBarra + 1, "funcionarios.dat");
    return caminho;
}

void LerSalario(float *salario) {
    char entrada[50];
    char *fim;
    float valor;

    while (1) {
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            clearerr(stdin);
            continue;
        }

        entrada[strcspn(entrada, "\n")] = '\0';

        for (int i = 0; entrada[i] != '\0'; i++) {
            if (entrada[i] == ',') {
                entrada[i] = '.';
            }
        }

        errno = 0;
        valor = strtof(entrada, &fim);

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (fim != entrada && *fim == '\0' && errno == 0) {
            *salario = valor;
            return;
        }

        printf("Salário inválido. Digite novamente: ");
    }
}

Funcionario *Criarlista() {
    Funcionario *funcionarios = calloc(100, sizeof(Funcionario));

    if (funcionarios == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }

    return funcionarios;
}

void CadastrarFuncionario(Funcionario *funcionarios) {

    for (int i = 0; i < 100; i++){  
        while (funcionarios[i].ID != 0) {
            i++;
            if (i >= 100) {
                printf("Limite de funcionários atingido.\n");
                return;
            }
        }
        int continuar = 1;

        printf("\nDigite o nome do funcionário: ");
        fgets(funcionarios[i].Nome, 30, stdin);

        printf("\nDigite o CEP do funcionário (formato: 00000-000): ");
        scanf("%9s", funcionarios[i].CEP);
        while(getchar() != '\n');

        printf("\nDigite a rua e o número do funcionário: ");
        fgets(funcionarios[i].Ruaenumero, 100, stdin);

        printf("\nDigite a cidade do funcionário: ");
        fgets(funcionarios[i].Cidade, 50, stdin);

        printf("\nDigite o estado do funcionário (ex.: SP): ");
        scanf("%2s", funcionarios[i].Estado);
        while(getchar() != '\n');

        printf("\nDigite o CPF do funcionário: (formato: xxx.xxx.xxx-xx): ");
        scanf("%14s", funcionarios[i].CPF);
        while (
            isdigit(funcionarios[i].CPF[0]) == 0 || // Até a linha 49 estou formatando o CPF para que seja digitado no formato correto, caso contrário, o usuário será solicitado a digitar novamente.
            isdigit(funcionarios[i].CPF[1]) == 0 ||
            isdigit(funcionarios[i].CPF[2]) == 0 ||
            funcionarios[i].CPF[3] != '.' ||
            isdigit(funcionarios[i].CPF[4]) == 0 ||
            isdigit(funcionarios[i].CPF[5]) == 0 ||
            isdigit(funcionarios[i].CPF[6]) == 0 ||
            funcionarios[i].CPF[7] != '.' ||
            isdigit(funcionarios[i].CPF[8]) == 0 ||
            isdigit(funcionarios[i].CPF[9]) == 0 ||
            isdigit(funcionarios[i].CPF[10]) == 0 ||
            funcionarios[i].CPF[11] != '-' ||
            isdigit(funcionarios[i].CPF[12]) == 0 ||
            isdigit(funcionarios[i].CPF[13]) == 0 ||
            funcionarios[i].CPF[14] != '\0') {
            printf("CPF inválido. Digite novamente (formato: xxx.xxx.xxx-xx): ");
            scanf("%14s", funcionarios[i].CPF);
        }
        while(getchar() != '\n'); // Limpa o buffer do teclado

        printf("\nDigite o cargo do funcionário: ");
        fgets(funcionarios[i].Cargo, 50, stdin);

        printf("\nDigite o salário do funcionário: ");
        LerSalario(&funcionarios[i].Salario);

        printf("\nDigite a data de admisão do funcionário (dd/mm/aaaa): ");
        scanf("%10s", funcionarios[i].DataAdmissao);
        while (
            isdigit(funcionarios[i].DataAdmissao[0]) == 0 ||
            isdigit(funcionarios[i].DataAdmissao[1]) == 0 ||
            funcionarios[i].DataAdmissao[2] != '/' ||
            isdigit(funcionarios[i].DataAdmissao[3]) == 0 ||
            isdigit(funcionarios[i].DataAdmissao[4]) == 0 ||
            funcionarios[i].DataAdmissao[5] != '/' ||
            isdigit(funcionarios[i].DataAdmissao[6]) == 0 ||
            isdigit(funcionarios[i].DataAdmissao[7]) == 0 ||
            isdigit(funcionarios[i].DataAdmissao[8]) == 0 ||
            isdigit(funcionarios[i].DataAdmissao[9]) == 0 ||
            funcionarios[i].DataAdmissao[10] != '\0' ) {
                printf("Data de admissão inválida. Digite novamente (dd/mm/aaaa): "); 
                scanf("%10s", funcionarios[i].DataAdmissao);  
        }
        while(getchar() != '\n'); // Limpa o buffer do teclado
        funcionarios[i].ID = i + 1;
        system("cls");
        printf("\nFuncionário cadastrado com sucesso!\n");
        printf("\nVocê deseja cadastrar outro funcionário? 1-Sim / 2-Não: \n");
        scanf("%d", &continuar);
        while(getchar() != '\n'); // Limpa o buffer do teclado

        if (continuar == 2) {
            system("cls");
            break; 
        } 

    }
}

void SalvarFuncionarios(Funcionario *funcionarios) {
    const char *caminho = ObterCaminhoArquivo();
    FILE *arquivo = fopen(caminho, "wb");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para salvar os dados.\n");
        return;
    }

    if (fwrite(funcionarios, sizeof(Funcionario), 100, arquivo) != 100) {
        printf("Erro ao gravar os dados dos funcionários.\n");
        fclose(arquivo);
        return;
    }
    fclose(arquivo);
    printf("Dados salvos em: %s\n", caminho);
}

void CarregarFuncionarios(Funcionario *funcionarios) {
    const char *caminho = ObterCaminhoArquivo();

    FILE *arquivo = fopen(caminho, "rb");

    if (arquivo == NULL) {
        printf("Nenhum arquivo de funcionários encontrado.\n");
        return;
    }

    int i = 0;

    while (i < 100 && fread(&funcionarios[i], sizeof(Funcionario), 1, arquivo) == 1) {
        i++;
    }

    fclose(arquivo);
}

void ExibirFuncionarios(Funcionario *funcionarios) {

    printf("\nLista de Funcionários:\n");{
    
        for (int i = 0; i < 100; i++) {

            if (funcionarios[i].ID != 0) {

                printf("\n--------------------------------------------------\n");
                printf("\nID: %d\n", funcionarios[i].ID);
                printf("\nNome: %s", funcionarios[i].Nome);
                printf("\nCEP: %s\n", funcionarios[i].CEP);
                printf("\nRua e número: %s", funcionarios[i].Ruaenumero);
                printf("\nCidade: %s", funcionarios[i].Cidade);
                printf("\nEstado: %s\n", funcionarios[i].Estado);
                printf("\nCPF: %s\n", funcionarios[i].CPF);
                printf("\nCargo: %s", funcionarios[i].Cargo);
                printf("\nSalário: %.2f\n", funcionarios[i].Salario);
                printf("\nData de Admissão: %s\n", funcionarios[i].DataAdmissao);
                printf("\n--------------------------------------------------\n");
            }
        }
            int continuar;

            printf("\nGostaria de voltar ao menu principal? 1-Sim: \n");
            scanf("%d", &continuar);
            while(getchar() != '\n'); // Limpa o buffer do teclado
          
            if (continuar == 1) {
                system("cls");
        }
    }
}

int EditarFuncionarios(Funcionario *funcionarios) {

    int id;

    printf("\n========== FUNCIONARIOS CADASTRADOS ==========\n");

    for (int i = 0; i < 100; i++) {

        if (funcionarios[i].ID != 0) {

            printf("\nID: %d | Nome: %s", 
                   funcionarios[i].ID, 
                   funcionarios[i].Nome);
        }
    }

    printf("\n==============================================\n");

    printf("\nQual funcionario deseja editar? Digite o ID: ");
    scanf("%d", &id);
    while (getchar() != '\n');

    for (int i = 0; i < 100; i++) {

        if (funcionarios[i].ID == id) {

            printf("\n========== FUNCIONARIO ENCONTRADO ==========\n");

            printf("\nNome atual: %s", funcionarios[i].Nome);
            printf("\nDigite o novo nome: ");
            fgets(funcionarios[i].Nome, 30, stdin);

            printf("\nCEP atual: %s\n", funcionarios[i].CEP);
            printf("\nDigite o novo CEP (formato: 00000-000): ");
            scanf("%9s", funcionarios[i].CEP);
            while (getchar() != '\n');

            printf("\nRua e número atual: %s", funcionarios[i].Ruaenumero);
            printf("\nDigite a nova rua e número: ");
            fgets(funcionarios[i].Ruaenumero, 100, stdin);

            printf("\nCidade atual: %s", funcionarios[i].Cidade);
            printf("\nDigite a nova cidade: ");
            fgets(funcionarios[i].Cidade, 50, stdin);

            printf("\nEstado atual: %s\n", funcionarios[i].Estado);
            printf("\nDigite o novo estado (ex.: SP): ");
            scanf("%2s", funcionarios[i].Estado);
            while (getchar() != '\n');

            printf("\nCPF atual: %s\n", funcionarios[i].CPF);
            printf("\nDigite o novo CPF: ");
            scanf("%14s", funcionarios[i].CPF);

            while (
                isdigit(funcionarios[i].CPF[0]) == 0 ||
                isdigit(funcionarios[i].CPF[1]) == 0 ||
                isdigit(funcionarios[i].CPF[2]) == 0 ||
                funcionarios[i].CPF[3] != '.' ||
                isdigit(funcionarios[i].CPF[4]) == 0 ||
                isdigit(funcionarios[i].CPF[5]) == 0 ||
                isdigit(funcionarios[i].CPF[6]) == 0 ||
                funcionarios[i].CPF[7] != '.' ||
                isdigit(funcionarios[i].CPF[8]) == 0 ||
                isdigit(funcionarios[i].CPF[9]) == 0 ||
                isdigit(funcionarios[i].CPF[10]) == 0 ||
                funcionarios[i].CPF[11] != '-' ||
                isdigit(funcionarios[i].CPF[12]) == 0 ||
                isdigit(funcionarios[i].CPF[13]) == 0 ||
                funcionarios[i].CPF[14] != '\0'
            ) {

                printf("\nCPF invalido. Digite novamente: ");
                scanf("%14s", funcionarios[i].CPF);
            }

            while (getchar() != '\n');

            printf("\nCargo atual: %s", funcionarios[i].Cargo);
            printf("\nDigite o novo cargo: ");
            fgets(funcionarios[i].Cargo, 50, stdin);

            printf("\nSalario atual: %.2f", funcionarios[i].Salario);
            printf("\nDigite o novo salario: ");
            LerSalario(&funcionarios[i].Salario);

            printf("\nData de admissao atual: %s", funcionarios[i].DataAdmissao);
            printf("\nDigite a nova data de admissao (dd/mm/aaaa): ");
            scanf("%10s", funcionarios[i].DataAdmissao);

            while (
                isdigit(funcionarios[i].DataAdmissao[0]) == 0 ||
                isdigit(funcionarios[i].DataAdmissao[1]) == 0 ||
                funcionarios[i].DataAdmissao[2] != '/' ||
                isdigit(funcionarios[i].DataAdmissao[3]) == 0 ||
                isdigit(funcionarios[i].DataAdmissao[4]) == 0 ||
                funcionarios[i].DataAdmissao[5] != '/' ||
                isdigit(funcionarios[i].DataAdmissao[6]) == 0 ||
                isdigit(funcionarios[i].DataAdmissao[7]) == 0 ||
                isdigit(funcionarios[i].DataAdmissao[8]) == 0 ||
                isdigit(funcionarios[i].DataAdmissao[9]) == 0 ||
                funcionarios[i].DataAdmissao[10] != '\0'
            ) {

                printf("\nData invalida. Digite novamente (dd/mm/aaaa): ");
                scanf("%10s", funcionarios[i].DataAdmissao);
            }

            while (getchar() != '\n');

            return 1;
        }
    }

    printf("\nFuncionario com ID %d nao encontrado.\n", id);

    return 0;
}

int ExcluirFuncionario(Funcionario *funcionarios) {

    int id;

    printf("\n========== FUNCIONARIOS CADASTRADOS ==========\n");

    for (int i = 0; i < 100; i++) {

        if (funcionarios[i].ID != 0) {

            printf("\nID: %d | Nome: %s", 
                   funcionarios[i].ID, 
                   funcionarios[i].Nome);
        }
    }

    printf("\n==============================================\n");

    printf("\nQual funcionario deseja excluir? Digite o ID: ");
    scanf("%d", &id);

    while (getchar() != '\n');

    for (int i = 0; i < 100; i++) {

        if (funcionarios[i].ID == id) {

            funcionarios[i].ID = 0;
            funcionarios[i].Nome[0] = '\0';
            funcionarios[i].Ruaenumero[0] = '\0';
            funcionarios[i].CEP[0] = '\0';
            funcionarios[i].Cidade[0] = '\0';
            funcionarios[i].Estado[0] = '\0';
            funcionarios[i].CPF[0] = '\0';
            funcionarios[i].Cargo[0] = '\0';
            funcionarios[i].Salario = 0.0;
            funcionarios[i].DataAdmissao[0] = '\0';

            return 1;
        }
    }
    return 0;
}

int main() {

    int opcao;
    int iniciar = 1;
    char mensagem[100] = "";

    Funcionario *funcionarios = Criarlista();

    CarregarFuncionarios(funcionarios);

    while (iniciar == 1) {

            printf("\n              Bem-vindo ao Sistema de RH!\n");

            printf("\n    =================================================\n");

        if (mensagem[0] != '\0') {
            printf("\n    %s\n", mensagem);
            mensagem[0] = '\0';
        }
        
            printf("\n    Escolha uma das opções do menu:\n");
            
            printf("\n    1 - Cadastrar funcionário\n");
            printf("    2 - Editar Funcionário\n");
            printf("    3 - Excluir Funcionário\n");
            printf("    4 - Exibir todos os funcionários\n");
            printf("    5 - Sair\n");
            
            printf("\n    =================================================\n\n");
            printf("Digite a opção desejada: \n\n");
            scanf("%d", &opcao);
        while (getchar() != '\n'); // Limpa o buffer do teclado

        switch (opcao) {
            
            case 1:
                system("cls");
                CadastrarFuncionario(funcionarios);
                SalvarFuncionarios(funcionarios);
                break;

            case 2:
                system("cls");

                if (EditarFuncionarios(funcionarios) == 1) {
                    SalvarFuncionarios(funcionarios);
                    strcpy(mensagem, "Funcionario editado com sucesso!");
                } else {
                    strcpy(mensagem, "Funcionario nao encontrado!");
                }

                system("cls");
                break;

            case 3:
                system("cls");

                if (ExcluirFuncionario(funcionarios) == 1) {
                    SalvarFuncionarios(funcionarios);
                    strcpy(mensagem, "Funcionario excluido com sucesso!");
                } else {
                    strcpy(mensagem, "Funcionario nao encontrado!");
                }

                system("cls");
                break;

            case 4:
                system("cls");
                CarregarFuncionarios(funcionarios);
                ExibirFuncionarios(funcionarios);
                break;

            case 5:
                system("cls");
                iniciar = 0;
                printf("Obrigado por usar o Sistema de RH!\n\n");
                break;

            default:
            system("cls");
            printf("Opção inválida. Selecione uma das opções do menu.\n");
        }
    }
    free(funcionarios);
}