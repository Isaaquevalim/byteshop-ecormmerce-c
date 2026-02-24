#include <stdio.h>   // printf, scanf, etc
#include <stdlib.h>  // system("cls"), system("pause")
#include <string.h>  // manipulação de strings
#include <locale.h> //biblioteca para usar acentuacao brasileira
#include "usuario.h" // funções de usuário
#include "admin.h"   // funções de administrador

/*
Desenvolvedores: Equipe ByteSoft(Isaque Valim, Ryan Catao, Gabriel Nascimento)
Versão: 1.0
14/11/2025
*/

/* 
    PROJETO: ByteShop - Sistema de Loja Virtual
    Este arquivo contém o menu principal do sistema.
    O usuário pode escolher entre acessar como cliente ou administrador.
*/

void menuPrincipal();

int main() {
	setlocale(LC_ALL, "portuguese");//ativa a acentuacao brasileira no terminal
	
    menuPrincipal(); // inicia o sistema chamando o menu principal
    return 0;
}

/* 
    Função menuPrincipal()
    Exibe o menu inicial do sistema e direciona o fluxo
    para as opções correspondentes.
*/
void menuPrincipal() {
    int opcao;

    do {
        system("cls"); // limpa a tela para melhor visualização
        printf("=======================================\n");
        printf("         BEM-VINDO À BYTESHOP\n");
        printf("=======================================\n");
        printf("1 - Login de Usuário\n");
        printf("2 - Cadastro de Usuário\n");
        printf("3 - Login de Administrador\n");
        printf("4 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        fflush(stdin); // limpa o buffer de entrada

        switch(opcao) {
            case 1:
                loginUsuario(); // realiza o login do cliente
                break;
            case 2:
                cadastrarUsuario(); // cadastra novo cliente
                break;
            case 3:
                loginAdmin(); // login de administrador
                break;
            case 4:
                printf("Saindo do sistema...\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
                system("pause");
        }
    } while(opcao != 4);
}

