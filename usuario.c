#include <stdio.h> // printf, scanf, fgets, fopen, etc
#include <stdlib.h> //system("cls")("pause")
#include <string.h> //strcmp, strcspn, etc. Manipulacao das strings
#include "usuario.h"//cabecalho deste modulo
#include "produtos.h" //usar as funcoes contidas em produtos.c

/*
Desenvolvedores: Equipe ByteSoft(Isaque Valim, Ryan Catao, Gabriel Nascimento)
Versão: 1.0
14/11/2025
*/

/*struct que representa um usuario da loja.
agrupa as informacoes principais em um unico bloco de dados*/
typedef struct {
    char nome[50]; //nome completo do usuario
    char login[30]; //nome de login do usuario
    char senha[20]; //senha do usuario
    char email[50]; //email do usuario
} Usuario;

/*Funcao cadastrarUsuario()
	tem como objetivo cadsatrar um novo usuario e salvar os seus dados no arquivo usuarios.txt
*/
void cadastrarUsuario() {
    Usuario u; // cria uma variavel do tipo usuario (para manipular cada variavel da struct, u.login, u.senha, etc)
    FILE *file; //ponteiro para manipular o arquivo

    system("cls");
    printf("===== Cadastro de Usuário =====\n");

    printf("Digite seu nome completo: \n");
    fflush(stdin);	//limpa o buffer de entrada do teclado
    fgets(u.nome, 50, stdin);	//le o nome completo
    u.nome[strcspn(u.nome, "\n")] = '\0'; // remove o \n (ENTER) do final da string, para evitar erros ao decorrer do programa

    printf("Digite o seu nome de login: \n");
    fflush(stdin);
    fgets(u.login, 30, stdin);
    u.login[strcspn(u.login, "\n")] = '\0';

    printf("Digite sua senha: \n");
    fflush(stdin);
    fgets(u.senha, 20, stdin);
    u.senha[strcspn(u.senha, "\n")] = '\0';

    printf("Digite o seu e-mail: \n");
    fflush(stdin);
    fgets(u.email, 50, stdin);
    u.email[strcspn(u.email, "\n")] = '\0';

	//Abre e/ou cria o arquivo de usuarios em modo append "a" (adicionar)
    file = fopen("data/usuarios.txt", "a"); 
    if(file == NULL){ //verifica se o arquivo existe
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

	//salva os dados de forma formatada, separados por ; (FulanodaSilva;Fulano;123;fulano@algo.com)
    fprintf(file, "%s;%s;%s;%s\n", u.nome, u.login, u.senha, u.email);
    fclose(file); //fecha o arquivo para evitar erros (uma boa pratica)

    printf("\nUsuário cadastrado com sucesso!\n");
    printf("Redirecionando para o login...\n");
    system("pause");
    system("cls");
    loginUsuario(); // chama a funcao login, vai direto para ela
}

/*Funcao loginUsuario()
Objetivo geral e validar o login do usuario, comparando os dados digitados com os ja contidos no arquivo
*/
void loginUsuario() {
	// Variaveis para armazenar os dados digitados
    char login[30], senha[20];
    char linha[200], loginArq[30], senhaArq[20], nome[50], email[50];
    int encontrado = 0; //variavel de controle (0 = nao encontrou, 1 = encontrou)

    system("cls");
    printf("===== Login de Usuário =====\n");
    
    printf("Login: ");
    fflush(stdin);//limpa o buffer de entrada do teclado
    fgets(login, 30, stdin);
    login[strcspn(login, "\n")] = '\0';// remove o \n (ENTER) do final da string, para evitar erros ao decorrer do programa

    printf("Senha: ");
    fflush(stdin);
    fgets(senha, 20, stdin);
    senha[strcspn(senha, "\n")] = '\0';

	// abre o arquivo em modo leitura "r" (read)
    FILE *file = fopen("data/usuarios.txt", "r");
    if(file == NULL) { // verifica se o arquivo existe
        printf("Erro ao abrir arquivo de usuários.\n");
        return;
    }

	//le linha por linha do aruqivo ate encontrar um usuari0 compativel com o digitado
    while(fgets(linha, sizeof(linha), file)) {
    	//sscanf separa os dados da linha usando ; como delimitador
        sscanf(linha, "%[^;];%[^;];%[^;];%[^\n]", nome, loginArq, senhaArq, email);
        
        //strcmp compara as strings, Retorna 0 se forem iguais
        if(strcmp(login, loginArq) == 0 && strcmp(senha, senhaArq) == 0) {
            encontrado = 1; // usuario encontrado
            break;
        }
    }

    fclose(file); // fecha o arquivo apos o uso
	
	// se encontrou o login e senha corretos = sucesso
    if(encontrado) {
        printf("\nLogin realizado com sucesso! Bem-vindo, %s!\n", nome);
        system("pause");
        menuUsuario(login); // abre o menu do usuário logado
    } else {
    	//caso nao encontrado, mensagem de erro
        printf("\nUsuário ou senha incorretos.\n");
        system("pause");
    }
}

/*FUncao menuUsuario()
responsavel por exibir as opcoes disponiveis para o usuario logado.
Guia o usuario entre as funcoes
*/
void menuUsuario(char *usuarioLogado){
	int opcao;
	
	do{
		system("cls");
		printf("===== MENU DO USUÁRIO =====\n");
		printf("Bem-vindo, %s!\n\n", usuarioLogado);
		printf("1 - Listar produtos\n");
		printf("2 - Editar meus dados\n");
		printf("3 - Excluir minha conta\n");
		printf("4 - Acessar carrinho\n");
		printf("5 - Sair\n");
		printf("Escolha uma opção: ");
		scanf("%d", &opcao);
		fflush(stdin);
		
		switch(opcao){
			case 1:
				listarProdutos(); //chama a funcao de editar produtos -> produtos.c
				break;
			case 2:
				editarUsuario(usuarioLogado); // chama a funcao de editar dados do usuario
				break;
			case 3:
				excluirUsuario(usuarioLogado); // chama a funcao de excluir os dados do usuario
				opcao = 5; // focrca a saida do menu apos exclusao do usuario
				break;
			case 4:
				menuCarrinho(usuarioLogado); // chama o menu do carrinho -> carrinho.c
				break;
			case 5:
				printf("Saindo...");
				break;
			default:
				printf("Opção inválida! Tente novamente.\n");
		}
		
		system("pause");
	}while (opcao != 5);
}

/*Funcao editarUsuario()
permite que o usuario edite seus dados de cadastro
*/
void editarUsuario(char *usuarioLogado) {
    FILE *file = fopen("data/usuarios.txt", "r");//abre o arquivo usuarios.txt para leitura
    FILE *temp = fopen("data/temp.txt", "w");//abre o arquivo temp.txt para escrita
    char linha[200];
    char nome[50], login[30], senha[20], email[50];
    char novoNome[50], novoLogin[30], novaSenha[20], novoEmail[50];
    int encontrado = 0;
	
	//verifica se os arquivos foram abertos corretamente
    if(!file || !temp) {
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    printf("===== EDITAR MEUS DADOS =====\n");
    printf("Digite o novo nome completo: ");
    fflush(stdin);//limpa o buffer de entrada do teclado
    fgets(novoNome, 50, stdin);//le com o fgets
    novoNome[strcspn(novoNome, "\n")] = '\0';//retira o \n do final da leitura

    printf("Digite o novo login: ");
    fflush(stdin);
    fgets(novoLogin, 30, stdin);
    novoLogin[strcspn(novoLogin, "\n")] = '\0';

    printf("Digite a nova senha: ");
    fflush(stdin);
    fgets(novaSenha, 20, stdin);
    novaSenha[strcspn(novaSenha, "\n")] = '\0';

    printf("Digite o novo e-mail: ");
    fflush(stdin);
    fgets(novoEmail, 50, stdin);
    novoEmail[strcspn(novoEmail, "\n")] = '\0';

    // Lê linha por linha e substitui os dados do usuário logado
    while(fgets(linha, sizeof(linha), file)) {
        sscanf(linha, "%[^;];%[^;];%[^;];%[^\n]", nome, login, senha, email);
        if(strcmp(login, usuarioLogado) == 0) {
            fprintf(temp, "%s;%s;%s;%s\n", novoNome, novoLogin, novaSenha, novoEmail);
            encontrado = 1;
        } else {
            fputs(linha, temp);
        }
    }

    fclose(file);//fecha o arquivo principal
    fclose(temp);//fecha o arquivo temporario
    
    remove("data/usuarios.txt");//exclui o arquivo principal
    rename("data/temp.txt", "data/usuarios.txt");//renomeia o temporario para o principal

    if(encontrado)
        printf("\nDados atualizados com sucesso!\n");
    else
        printf("\nUsuário não encontrado!\n");
}

/*Funcao excluirUsuario()
remove o cadastro do usuario logado do arquivo usuarios.txt.
para isso, copia todos os outros usuarios para um novo arquivo temporario.
*/
void excluirUsuario(char *usuarioLogado) {
    FILE *file = fopen("data/usuarios.txt", "r"); //cria o ponteiro e ja abre usuarios.txt para leitura
    FILE *temp = fopen("data/temp.txt", "w"); //cria o ponteiro e ja abre temp.txt para escrita
    char linha[200];
    char nome[50], login[30], senha[20], email[50];
    int encontrado = 0;
	
	// verifica se os dois arquivos foram abertos corretamente
    if(!file || !temp) {
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    // copia todas as linhas exceto a do usuario logado
    while(fgets(linha, sizeof(linha), file)) {
        sscanf(linha, "%[^;];%[^;];%[^;];%[^\n]", nome, login, senha, email);
        if(strcmp(login, usuarioLogado) != 0)
            fputs(linha, temp);
        else
            encontrado = 1;
    }

    fclose(file);//exclui o arquivo principal
    fclose(temp);//fecha o arquivo temporario
    
    remove("data/usuarios.txt");//exclui o arquivo principal
    rename("data/temp.txt", "data/usuarios.txt");//renomeia o temporario para o principal

    if(encontrado)
        printf("\nConta excluída com sucesso!\n");
    else
        printf("\nUsuário não encontrado!\n");
}
