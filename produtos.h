/*Protegem contra a inclusao multipla, o que geraria erro de definicao de funcao ou variavel*/
#ifndef PRODUTOS_H // verifica se USUARIO_H ainda noa foi definido 
#define PRODUTOS_H // Define USUARIO_H avisando que o conteudo deste arquivo ja foi incluido

//estrutura base de um produto no sistema
typedef struct{
	int id; //identificador unico do produto
	char nome[50];//NOme do produto
	char categoria[30];//categoria do protudo (periferico, hardware, etc.)
	float preco;//preco em reais
	int estoque;//quantidade disponivel
} Produto;

//declaracoes das funcoes que pertencem o modulo do usuario (usuario.c), apenas dizem que as mesmas existem ao compilador
void adicionarProduto();

void listarProdutos();

void editarProduto();

void removerProduto();

#endif
