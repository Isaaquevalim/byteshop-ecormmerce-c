/*Protegem contra a inclusao multipla, o que geraria erro de definicao de funcao ou variavel*/
#ifndef USUARIO_H // verifica se USUARIO_H ainda noa foi definido 
#define USUARIO_H // Define USUARIO_H avisando que o conteudo deste arquivo ja foi incluido


//declaracoes das funcoes que pertencem o modulo do usuario (usuario.c), apenas dizem que as mesmas existem ao compilador
void cadastrarUsuario();
void loginUsuario();
void menuUsuario(char *usuarioLogado);
void editarUsuario(char *usuarioLogado);
void excluirUsuario(char *usuarioLogado);

#endif
