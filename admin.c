#include <stdio.h> // printf, scanf, fgets, fopen, etc
#include <stdlib.h> //system("cls")("pause")
#include <string.h> //strcmp, strcspn, etc. Manipulacao das strings
#include "admin.h" // cabecalho desse modulo
#include "produtos.h" //para usar as funcoes de administracao da area de produtos cadastrados

/*
Desenvolvedores: Equipe ByteSoft(Isaque Valim, Ryan Catao, Gabriel Nascimento)
Versão: 1.0
14/11/2025
*/

/*Funcao loginAdmin()
Tem como objetivo realizar o login do admin
verifica se os dados batem com os salvos
*/
void loginAdmin() {
    FILE *arquivo;           // Ponteiro para arquivo (armazenará os admins)
    char login[50], senha[50];
    char loginLido[50], senhaLida[50];
    int encontrado = 0;      // para saber se achou o admin

    system("cls");
    printf("==== LOGIN DE ADMINISTRADOR ====\n");
    printf("Digite o login: ");
    fgets(login, sizeof(login), stdin); // le o nome completo
    login[strcspn(login, "\n")] = '\0';  // Remove o \n (ENTER) final

    printf("Digite a senha: ");
    fgets(senha, sizeof(senha), stdin);
    senha[strcspn(senha, "\n")] = '\0';

    // Abre o arquivo que contém os administradores cadastrados em modo de leitura "r" (read)
    arquivo = fopen("data/admins.txt", "r");

    // Caso o arquivo não exista, cria um admin padrão
    if (arquivo == NULL) {
        printf("\nNenhum administrador encontrado. Criando admin padrão...\n");
        arquivo = fopen("data/admins.txt", "w");
        fprintf(arquivo, "admin;1234\n");
        fclose(arquivo);
        printf("Admin padrão criado (login: admin / senha: 1234)\n");
        return;
    }

    // Lê linha por linha e compara o login/senha
    while (fscanf(arquivo, "%49[^;];%49[^\n]\n", loginLido, senhaLida) == 2) {
    	//strcmp compara as strings, Retorna 0 se forem iguais
        if (strcmp(login, loginLido) == 0 && strcmp(senha, senhaLida) == 0) {
            encontrado = 1; //se encontrado retorna valor de 1
            break;
        }
    }

    fclose(arquivo); //fecha o arquivo

	// se encontrado, sucesso
    if (encontrado) {
        printf("\nLogin realizado com sucesso!\n");
        system("pause");
        menuAdmin(login); // Chama o menu principal do admin
    } else {
    	//caso nao, o contrario
        printf("\nLogin ou senha incorretos.\n");
        system("pause");
    }
}

/*Função menuAdmin()
Exibe o menu principal do administrador.
*/
void menuAdmin(char *adminLogado) {
    int opcao;

	//menu CRUD para o administrador
    do {
        system("cls");
        printf("==== MENU DO ADMIN (%s) ====\n", adminLogado);
        printf("1 - Adicionar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Editar produto\n");
        printf("4 - Remover produto\n");
        printf("5 - Adicionar novo admin\n");
        printf("6 - Remover admin\n");
        printf("7 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        fflush(stdin); // Limpa buffer de entrada do teclado

        switch (opcao) {
            case 1:
                adicionarProduto(); // chama a funcao de adicionar produto
                break;
            case 2:
                listarProdutos(); // chama a funcao de listar produtos
                break;
            case 3:
                editarProduto(); // chama a funcao de adicionar produto
                break;
            case 4:
                removerProduto(); // chama a funcao de remover produto
                break;
            case 5:
                adicionarAdmin(); // chama a funcao de adicionar o Admin
                break;
            case 6:
                removerAdmin(); // chama a funcao de remover admins
                break;
            case 7:
                printf("Saindo do menu de admin...\n");
                break;
            default:
                printf("Opcao invalida.\n");
                system("pause");
        }

    } while (opcao != 7); //enquanto opcao for diferente de 7
}

/*Função adicionarAdmin()
 Permite que o admin ja cadastrado cadastre outros admins
*/
void adicionarAdmin() {
    FILE *arquivo; // Ponteiro para arquivo (armazenará os admins)
    char login[50], senha[50];

    system("cls");
    printf("==== ADICIONAR NOVO ADMIN ====\n");
    printf("Login do novo admin: ");
    fgets(login, sizeof(login), stdin); //le o login do novo admin
    login[strcspn(login, "\n")] = '\0'; //retira o \n (ENTER)

    printf("Senha do novo admin: ");
    fgets(senha, sizeof(senha), stdin);
    senha[strcspn(senha, "\n")] = '\0';

	//abre o arquivo de admins em modo append "a" (adicionar)
    arquivo = fopen("data/admins.txt", "a");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de administradores.\n");
        return;
    }

	//escreve no arquivo em formato login;senha
    fprintf(arquivo, "%s;%s\n", login, senha);
    fclose(arquivo); // fecha o arquivo

    printf("\nNovo administrador adicionado com sucesso!\n");
    system("pause");
}

/*Função removerAdmin()
  Remove os dados de login de um determinado admin
*/
void removerAdmin() {
    FILE *arquivo, *temp; // Ponteiro para arquivo (armazenará os admins)
    char login[50], loginRemover[50], senha[50];
    int encontrado = 0; // para manipular () nao encontrado, 1 encontrado)

    system("cls");
    printf("==== REMOVER ADMIN ====\n");
    printf("Digite o login do admin que deseja remover: ");
    fgets(loginRemover, sizeof(loginRemover), stdin);//le o que foi digitado
    loginRemover[strcspn(loginRemover, "\n")] = '\0'; // retira o \n (enter)

	//abre o arquivo de admins em modo de leitura "r" (read)
    arquivo = fopen("data/admins.txt", "r");
    //abre o arquivo temporario em modo de escrever "w"(write)
    temp = fopen("data/temp.txt", "w");

	//se os arquivos estiverem vazios ou nao existam, mensagem de erro
    if (arquivo == NULL || temp == NULL) {
        printf("Erro ao acessar os arquivos.\n");
        return;
    }

    // Copia todos os admins, exceto o que será removido
    while (fscanf(arquivo, "%49[^;];%49[^\n]\n", login, senha) == 2) {
    	//strcmp compara as strings, Retorna 0 se forem iguais
        if (strcmp(login, loginRemover) != 0) {
        	//salva no arquivo em formato login;senha
            fprintf(temp, "%s;%s\n", login, senha);
        } else {
            encontrado = 1;
        }
    }

    fclose(arquivo);//fecha o arquivo principal
    fclose(temp);//fecha o arquivo temporario

    remove("data/admins.txt");//apaga o arquivo principal admins (sem as alteracoes)
    rename("data/temp.txt", "data/admins.txt"); //renomeia o temp.txt p/ admins.txt (ja alterado, tornando o principal)

    if (encontrado) {
        printf("\nAdministrador removido com sucesso!\n");
    } else {
        printf("\nAdministrador nao encontrado.\n");
    }

    system("pause");
}
