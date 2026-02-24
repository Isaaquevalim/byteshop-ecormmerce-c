#include <stdio.h>   // printf, scanf, FILE, fprintf, fscanf, fclose
#include <stdlib.h>  // system(), exit()
#include <string.h>  // strcmp, strcspn
#include "produtos.h" // Cabeçalho desse módulo

/*
Desenvolvedores: Equipe ByteSoft(Isaque Valim, Ryan Catao, Gabriel Nascimento)
Versão: 1.0
14/11/2025
*/

/*Funcao adicionarProduto()
Cadastra um novo produto no arquivo produtos.txt
apenas admins conseguiram utilizar essa funcao
*/

void adicionarProduto(){
	FILE *arquivo; // declara um ponteiro de arquivo chamado arquivo
	Produto p; //para manipular as variaveis da struct apenas com p.produto p.algo
	
	system("cls");
	printf("==== ADICIONAR PRODUTO ====\n");
	
	printf("Digite a ID do produto: \n");
	scanf("%d", &p.id);
	fflush(stdin);//limpa o buffer de entrada do teclado
	
	printf("Digite o nome do produto: \n");
	fgets(p.nome, sizeof(p.nome), stdin);//le uma string de forma segura
	p.nome[strcspn(p.nome , "\n")] = '\0';//retira o \n (enter) lido no fgets. para evitar problemas de leitura da string
	
	printf("Digite a categoria do produto: \n");
	fgets(p.categoria, sizeof(p.categoria), stdin);
	p.categoria[strcspn(p.categoria, "\n")] = '\0';
	
	printf("Digite o preço: \n");
	scanf("%f", &p.preco);
	fflush(stdin);
	
	printf("Digite o estoque do produto: \n");
	scanf("%d", &p.estoque);
	fflush(stdin);//limpa o buffer de entrada do teclado
	
	//abre e/ou cria o arquivo em modo append "a" (adicionar)
	arquivo = fopen("data/produtos.txt", "a");
	if (arquivo == NULL){//se o arquivo nao existir 
		printf("Erro ao abrir o arquivo de produtos.\n");
		system("pause");
		return;
	}
	//grava os dados no arquivo, formatados em id;nome;categoria;12.432;estoque
	fprintf(arquivo, "%d;%s;%s;%.2f;%d\n", p.id, p.nome, p.categoria, p.preco, p.estoque);
	fclose(arquivo);//fecha o arquivo
	
	printf("\nProduto adicionado com sucesso!\n");
	system("pause");
}

/*Funcao listarProduto()
funcao que lista todos os produtos criados
tem uso tanto para os admins quanto para os usuarios
*/
void listarProdutos(){
	FILE *arquivo;// declara um ponteiro de arquivo chamado arquivo
	Produto p; //para manipular as variaveis da struct apenas com p.produto p.algo
	
	system("cls");
	printf("==== LISTA DE PRODUTOS ====\n");
	
	//abre o arquivo em modo de leituro "r" (read)
	arquivo = fopen("data/produtos.txt", "r");
	if (arquivo == NULL){
		printf("Nenhum produto cadastrado ainda.\n");
		system("pause");
		return;
	}
	
	//le linha por linha e mostra produto por produto
	while (fscanf (arquivo, "%d;%49[^;];%29[^;];%f;%d\n", &p.id, p.nome,p.categoria, &p.preco, &p.estoque) == 5){
		printf("ID: %d\n", p.id);
		printf("Nome: %s\n", p.nome);
		printf("Categoria: %s\n", p.categoria);
		printf("Preço: %.2f\n", p.preco );
		printf("Estoque: %d unidades\n", p.estoque);
		printf("------------------------------------\n");
	}
	
	fclose(arquivo);//fecha o arquivo
	system("pause");
}

/*Funcao editarProduto()
Permite a edicao de produtos ja cadastrados no arquivo produtos.txt
Apenas admins poderam utilizar essa funcao
*/
void editarProduto(){
	FILE *arquivo, *temp;// declara um ponteiro de arquivo chamado arquivo e um chamado temp
	Produto p; //para manipular as variaveis da struct apenas com p.produto p.algo
	int idEditar, encontrado = 0;//para manipular o fluxo do programa com verdadeiro ou falso
	
	system("cls");
	printf("==== EDITAR PRODUTO ====\n");
	printf("Digite o ID do produto que deseja editar: ");
	scanf("%d", &idEditar);
	fflush(stdin); //limpa o bufffer de entrada do teclado
	
	//abre produtos.txt para leitura
	arquivo = fopen("data/produtos.txt", "r");
	//abre temp.txt para escrita
	temp = fopen("data/temp.txt", "w");
	
	if (arquivo == NULL || temp == NULL){
		printf("Erro ao abrir os arquivos.\n");
		return;
	}
	
	//le linha por linha para encontrar os daos
	// se a quantidade de itens lidos forem iguais a 5, sucesso
	while(fscanf(arquivo, "%d;%49[^;];%29[^;];%f;%d\n", &p.id, p.nome, p.categoria, &p.preco, &p.estoque) == 5) {
		if (p.id == idEditar){
			encontrado = 1;
			printf("Novo nome do produto: \n");
			fgets(p.nome, sizeof(p.nome), stdin); //le com seguranca o que foi digiado
			p.nome[strcspn(p.nome, "\n")] = '\0';//limpa o \n ligo pelo fgets
			
			printf("Nova categoria do produto: \n");
			fgets(p.categoria, sizeof(p.categoria), stdin); //le com seguranca o que foi digiado
			p.categoria[strcspn(p.categoria, "\n")] = '\0';//limpa o \n ligo pelo fgets
			
			printf("Digite o novo preço do produto: ");
			scanf("%f", &p.preco);
			fflush(stdin);
			
			printf("Digite o novo estoque do protudo: ");
			scanf("%d", &p.estoque);
			fflush(stdin);
		}
		//salva os novos dados no arquivo temp.txt, formatados em nome;categoria;12,32(preco);12(estoque)
		fprintf(temp, "%d;%s;%.2f;%d\n", p.id, p.nome, p.categoria, p.preco, p.estoque);
	}	

	fclose(arquivo);//fecha o arquivo principal
	fclose(temp);//fecha o arquivo temporario

	remove("produtos.txt");//exclui o arquivo principal
	rename("temp.txt", "produtos.txt");//renomeia o temp.txt para produtos.txt (tornando o principal)
	
	if(encontrado){
		printf("\nProduto atualizado com sucesso!\n");
	}else{
		printf("\nProduto não encontrado.\n");
	}
	
	system("pause");
}

/*funcao remmoverProduto()
Remove um produto do arquivo com base em seu ID
Apenas admins teram acesso a essa funcao
*/
void removerProduto(){
	FILE *arquivo, *temp; // declara um ponteiro de arquivo chamado arquivo e um chamado temp
	Produto p;//para manipular as variaveis da struct apenas com p.produto p.algo
	int idRemover, encontrado = 0;
	
	system("cls");
	printf("==== REMOVER PRODUTO ====\n");
	printf("Digite o ID do produto a ser removido: \n");
	scanf("%d", &idRemover);
	fflush(stdin); //limpa o buffer de entrada do teclado
	
	//abre produtos.txt para leitura
	arquivo = fopen("produtos.txt", "r");
	//abre temp.txt para escrita
	temp = fopen("temp.txt", "w");
	
	if(arquivo == NULL || temp == NULL){
		printf("Erro ao abrir os arquivos.\n");
		return;
	}
	
	// Lê cada linha do arquivo de produtos.txt, separando os campos conforme o padrão.
	// se a quantidade de itens lidos forem iguais a 5, sucesso
	while (fscanf(arquivo, "%d;%49[^;];%29[^;];%f;%d\n", &p.id, p.nome, p.categoria, &p.preco, &p.estoque) == 5) {
		
		/*se o ID do produto atual for diferente do escolhido para remover
		o produto e regravado no arquivo temporario (é mantido)
		Caso contrario, o produto e pulado do salvamento, simulando a exclusao do mesmo
		*/
        if (p.id != idRemover)
            fprintf(temp, "%d;%s;%s;%.2f;%d\n", p.id, p.nome, p.categoria, p.preco, p.estoque);
        else
            encontrado = 1;//marca que foi encontrado e removido
	}

	fclose(arquivo);//fecha produtos.txt
	fclose(temp);//fecha temp.txt
	
	remove("data/produtos.txt");//exclui produtos.txt
	rename("data/temp.txt", "data/produtos.txt");//renomei temp.txt -> produtos.txt
	
	if(encontrado)
		printf("\nProduto removido com sucesso!\n");
	else
		printf("\nProduto não encontrado.\n");
	system("pause");
}

/*Funcao para buscarProduto()
Usada principalmente para um usuario utiliza
*/
void buscarProduto() {
    FILE *arquivo = fopen("data/produtos.txt", "r"); // declara um ponteiro de arquivo chamado arquivo e ja abre o arquivo em modo de leitura "r"
    if (arquivo == NULL) { // se nao houver nada no arquivo
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    Produto p; //para manipular as variaveis da struct apenas com p.produto p.algo
    char nomeBusca[50];
    int encontrado = 0;

    fflush(stdin);//limpa o buffer de entrada do teclado
    printf("\nDigite o nome do produto que deseja buscar: ");
    fgets(nomeBusca, sizeof(nomeBusca), stdin);//le o que foi escrito
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0'; //limpa o \n lido pelo fgets

	// Lê cada linha do arquivo de produtos.txt, separando os campos conforme o padrão.
	// se a quantidade de itens lidos forem iguais a 5, sucesso
    while (fscanf(arquivo, "%d;%49[^;];%29[^;];%f;%d\n", &p.id, p.nome, p.categoria, &p.preco, &p.estoque) == 5) {
    	
    	/*Compara o nome digitado com o nome do produto no arquivo (sem diferenciar maiusculo e minusculo)
		se for igual, mostra todos os dados referentes aos produtos encontrados
		marca que o produto foi encontrado e interrompe o loop
		*/
        if (stricmp(p.nome, nomeBusca) == 0) {
            printf("ID: %d | Nome: %s | Categoria: %s | Preco: R$%.2f | Estoque: %d\n",
                   p.id, p.nome, p.categoria, p.preco, p.estoque);
            encontrado = 1;
            break;
        }
    }

	//nao encontrado
    if (!encontrado)
        printf("\nProduto nao encontrado.\n");

    fclose(arquivo);//fecha o arquivo
}
