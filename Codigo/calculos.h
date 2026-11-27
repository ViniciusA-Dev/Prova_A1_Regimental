#ifndef CALCULOS_H
#define CALCULOS_H

#define MAX_MATRIZES 5
#define MAX_DIMENSAO 5
#define TAMANHO_LINEAR_MAXIMO (MAX_DIMENSAO * MAX_DIMENSAO)

// Protótipos das funções do sistema
void lerMatriz(int identificadorMatriz, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO]);
void exibirMatriz(int identificadorMatriz, int quantidadeLinhas, int quantidadeColunas, double dadosMatriz[]);

// Operações em Cadeia (todas as matrizes cadastradas)
int somarMatrizesEmCadeia(int quantidadeMatrizes, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO], double resultadoDados[], int *resultadoLinhas, int *resultadoColunas);
int subtrairMatrizesEmCadeia(int quantidadeMatrizes, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO], double resultadoDados[], int *resultadoLinhas, int *resultadoColunas);
int multiplicarMatrizesEmCadeia(int quantidadeMatrizes, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO], double resultadoDados[], int *resultadoLinhas, int *resultadoColunas);
int dividirMatrizesEmCadeia(int quantidadeMatrizes, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO], double resultadoDados[], int *resultadoLinhas, int *resultadoColunas);

// Operações Específicas entre Duas Matrizes Escolhidas
int somarDuasMatrizes(int linhasA, int colsA, double dadosA[], int linhasB, int colsB, double dadosB[], double resultadoDados[], int *resLinhas, int *resCols);
int subtrairDuasMatrizes(int linhasA, int colsA, double dadosA[], int linhasB, int colsB, double dadosB[], double resultadoDados[], int *resLinhas, int *resCols);
int multiplicarDuasMatrizes(int linhasA, int colsA, double dadosA[], int linhasB, int colsB, double dadosB[], double resultadoDados[], int *resLinhas, int *resCols);
int dividirDuasMatrizes(int linhasA, int colsA, double dadosA[], int linhasB, int colsB, double dadosB[], double resultadoDados[], int *resLinhas, int *resCols);

double calcularDeterminante(int quantidadeLinhas, int quantidadeColunas, double dadosMatriz[]);
int calcularInversa(int quantidadeLinhas, int quantidadeColunas, double dadosMatriz[], double inversaDados[]);

#endif
