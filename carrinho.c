#include <stdio.h>   // printf, scanf, fopen, fclose, fprintf, fgets
#include <stdlib.h>  // system(), remove()
#include <string.h>  // strcmp, strcspn
#include "carrinho.h" //cabecalho das funcoes
#include "produtos.h" // para usar listarProdutos() e acessar dados dos produtos

/*
Desenvolvedores: Equipe ByteSoft(Isaque Valim, Ryan Catao, Gabriel Nascimento)
Versão: 1.0
14/11/2025
*/

/*Funcao menuCarrinho()
Exibe as funcionalidades possiveis dentro do carrinho para o usuario
*/
void menuCarrinho(char *usuarioLogado){
	int opcao;
	
	//menu CRUD do carrinho para o usuario
	do{
		system("cls");
		printf("===== CARRINHO DE COMPRAS =====\n");
		printf("Usuário: %s\n\n", usuarioLogado);
		printf("1 - Ver carrinho\n");
		printf("2 - Adicionar produto\n");
		printf("3 - Remover produto\n");
		printf("4 - Finalizar compra\n");
		printf("5 - Voltar\n");
		printf("Escolha uma opção: \n");
		scanf("%d", &opcao);
		fflush(stdin); //limpa o buffer
		
		switch(opcao){
			case 1:
				listarCarrinho(usuarioLogado); // chama a funcao de listar carrinho
				break;
			case 2:
				adicionarAoCarrinho(usuarioLogado); // chama a funcao de adicionar um produtp ao carrinho
				break;
			case 3:
				removerDoCarrinho(usuarioLogado); // chama a funcao de remover um produto do carrinho
				break;
			case 4:
				finalizarCompra(usuarioLogado); // chama a funcao de finalizar a compra
				break;
			case 5:
				printf("Voltando ao menu de usuário...\n");
				break;
			default:
				printf("Opção inválida! Tente novamente.\n");
		}
	}while (opcao != 5);
	system("pause");

}

void adicionarAoCarrinho(char *usuarioLogado){
	int id, quantidade;
	char nomeProd[50], categoria[30];
	float preco;
	FILE *produtos, *carrinho;
	
	system("cls");
	listarProdutos();
	
	printf("Digite o ID do produto que deseja adicionar: ");
	scanf("%d", &id); //le o numero do id
	fflush(stdin);
	
	printf("Digite a quantidade desejada: ");
    scanf("%d", &quantidade);
    fflush(stdin);
	
	//abre o arquivo de produtos em modo leitura, para verificar se o ID digitado existe
	produtos = fopen("data/produtos.txt", "r");
	if (!produtos){
		printf("Erro ao abrir o arquivo de produtos!\n");
		return;
	}
	
	// Cria o nome do arquivo do carrinho do cliente (ex: carrinho_Fulaninho.txt), para cada usuario ter o seu proprio carrinho
	char nomeArquivo[100];
	sprintf(nomeArquivo, "data/carrinho_%s.txt", usuarioLogado);
	//abre o arquivo do carrinho em modo append(adicionar)
	carrinho = fopen(nomeArquivo, "a");
	if(!carrinho){
		printf("Erro ao abrir o carrinho de usuário\n");
		fclose(produtos);//caso nao abra oarquivo do carirnho, fecha o de produtos para evitar algum erro do sistema
		return;
	}
	
	int idArq, estoque;
	int encontrado = 0;
	
	//le cada produto e verifica o ID
	while(fscanf(produtos, "%d;%49[^;];%29[^;];%f;%d\n", &idArq, nomeProd, categoria, &preco, &estoque) == 5){
		if (idArq == id){
			//escreve no arquivo com o produto adicionado, no formato: id;nome;quantidade;preco
			fprintf(carrinho, "%d;%s;%d;%.2f\n", id, nomeProd, quantidade, preco);
			encontrado = 1;//sinaliza que encontrou o id e deu tudo certo
			break;
		}
	}
	
	//fecha os arquivos utilizados
	fclose(produtos);
	fclose(carrinho);
	
	if(encontrado){
		printf("\nProduto adicionado ao carrinho!\n");
	}else{
		printf("\nProduto não encontrado.\n");
	}
}

/*Funcao listarCarrrinho()
mostra todos os produtos que estao no carrinho do usuario
*/
void listarCarrinho(char *usuarioLogado){
	char nomeArquivo[100];
	sprintf(nomeArquivo, "data/carrinho_%s.txt", usuarioLogado);
	FILE *carrinho = fopen(nomeArquivo, "r"); //abre carrinho em modo de leitura "r"
	
	if (!carrinho){
		printf("Carrinho vazio ou inexistente.\n");
		return;
	}
	
	char nomeProd[50];
	int id, quantidade;
	float preco, total = 0;
	
	printf("==== ITENS NO CARRINHO ====\n");
	
	//le as informacoes dos produtos contidos no carrinho
	while (fscanf(carrinho, "%d;%49[^;];%d;%f\n", &id, nomeProd, &quantidade, &preco) == 4){
		printf("ID: %d\nProduto: %s\nQuantidade: %d\nPreço unitário: R$ %.2f\n\n", id, nomeProd, quantidade, preco);
		total += preco * quantidade; //faz a conta do total do valor do carrinho
		
		
	}
	
		printf("Total: R$ %.2f\n", total);
		
		fclose(carrinho);
		system("pause");
}

/*Funcao removerDoCarrinho()
remove um item especifico do carrinho do usuario
*/
void removerDoCarrinho(char *usuarioLogado){
	char nomeArquivo[100];
	sprintf(nomeArquivo, "data/carrinho_%s.txt", usuarioLogado); // salva o nome do arquivo com o nome carrinho_alguem.txt(nome do cliente)
	FILE *carrinho = fopen(nomeArquivo, "r"); //abre o arquivo carrinho em modo leitura
	FILE *temp = fopen("data/temp.txt", "w"); //abre temp em modo escrita
	
	if(!carrinho || !temp){
		printf("Erro ao abrir arquivos!\n");
		return;
	}
	
	int idRemover, id, qtd;
	char nomeProd[50]; // para salvar o nome do produto que deseja excluir
	float preco;
	int encontrado = 0;
	
	printf("Digite o ID do produto que deseja remover: ");
	scanf("%d", &idRemover);
	fflush(stdin);
	
	//copia todos os itens ja contidos no carrinho, menos o que sera removido
	while(fscanf(carrinho, "%d;%49[^;];%d;%f\n", &id, nomeProd, &qtd, &preco) == 4){
		if(id != idRemover)
			fprintf(temp, "%d;%s;%d;%.2f\n", id, nomeProd, qtd, preco);
		else
			encontrado = 1;
	}
	
	fclose(carrinho); //fecha o arquivo do carrinho
	fclose(temp); //fecha o arquivo temporario
	
	remove(nomeArquivo); //apaga o arquivo antigo sem as alteracoes
	rename("data/temp.txt", nomeArquivo); //renomeia o arquivo temporairo para o principal, agora com as alteracoes
	
	if(encontrado)
		printf("\nProduto removido com sucesso!\n");
	else
		printf("\nProduto não encontrado no carrinho.\n");
}

/*Funcao finalizarCompra()
simula a finalizacao da compra, limpando o carrinho
*/
void finalizarCompra(char *usuarioLogado){
	char nomeArquivo[100];
	sprintf(nomeArquivo, "data/carrinho_%s.txt", usuarioLogado);
	
	printf("===== FINALIZAR COMPRA =====\n");
	printf("Obrigado por comprar na ByteShop!\n");
	remove(nomeArquivo); //exclui o arquivo do carrinho (liumpa ele)
	printf("Seu carrinho foi esvaziado com sucesso.\n");
}
