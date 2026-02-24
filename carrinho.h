#ifndef CARRINHO_H // verifica se CARRINHO_H ainda noa foi definido 
#define CARRINHO_H // Define CARRINHO_H avisando que o conteudo deste arquivo ja foi incluido

void menuCarrinho(char *usuarioLogado);
void adicionarAoCarrinho(char *usuarioLogado);
void listarCarrinho(char *usuarioLogado);
void removerDoCarrinho(char *usuarioLogado);
void finalizarCompra(char *usuarioLogado);

/*Aqui as funcoes sao declaradas com: (char *usuarioLogado) para que cada usuario do sistema tenha o seu proprio arquivo com
seu nome salvo no mesmo -> carrinho_isaque.txt*/

#endif
