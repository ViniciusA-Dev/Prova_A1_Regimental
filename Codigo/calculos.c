#include <stdio.h>
#include "calculos.h"

void lerMatriz(int identificadorMatriz, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO]) {
    do {
        printf("-> Informe a quantidade de linhas da Matriz %d (1 a %d): ", identificadorMatriz + 1, MAX_DIMENSAO);
        scanf("%d", &vetorLinhas[identificadorMatriz]);
        printf("-> Informe a quantidade de colunas da Matriz %d (1 a %d): ", identificadorMatriz + 1, MAX_DIMENSAO);
        scanf("%d", &vetorColunas[identificadorMatriz]);

        if (vetorLinhas[identificadorMatriz] <= 0 || vetorLinhas[identificadorMatriz] > MAX_DIMENSAO ||
            vetorColunas[identificadorMatriz] <= 0 || vetorColunas[identificadorMatriz] > MAX_DIMENSAO) {
            printf("[Aviso] Dimensoes fora do limite permitidos. Por favor, tente novamente.\n\n");
        }
    } while (vetorLinhas[identificadorMatriz] <= 0 || vetorLinhas[identificadorMatriz] > MAX_DIMENSAO ||
             vetorColunas[identificadorMatriz] <= 0 || vetorColunas[identificadorMatriz] > MAX_DIMENSAO);

    printf("\n[Preencha os elementos da Matriz %d]\n", identificadorMatriz + 1);
    int indiceLinha = 0;
    while (indiceLinha < vetorLinhas[identificadorMatriz]) {
        int indiceColuna = 0;
        while (indiceColuna < vetorColunas[identificadorMatriz]) {
            int indiceLinear = indiceLinha * vetorColunas[identificadorMatriz] + indiceColuna;
            printf("  Elemento [%d][%d]: ", indiceLinha, indiceColuna);
            scanf("%lf", &matrizesDados[identificadorMatriz][indiceLinear]);
            indiceColuna++;
        }
        indiceLinha++;
    }
}

void exibirMatriz(int identificadorMatriz, int quantidadeLinhas, int quantidadeColunas, double dadosMatriz[]) {
    if (identificadorMatriz > 0) {
        printf("\n--- Matriz %d (%dx%d) ---\n", identificadorMatriz, quantidadeLinhas, quantidadeColunas);
    } else {
        printf("\n--- Matriz Resultado (%dx%d) ---\n", quantidadeLinhas, quantidadeColunas);
    }

    int indiceLinha = 0;
    while (indiceLinha < quantidadeLinhas) {
        printf(" | ");
        int indiceColuna = 0;
        while (indiceColuna < quantidadeColunas) {
            int indiceLinear = indiceLinha * quantidadeColunas + indiceColuna;
            printf("%8.2lf ", dadosMatriz[indiceLinear]);
            indiceColuna++;
        }
        printf(" |\n");
        indiceLinha++;
    }
}

// Operações em Cadeia
int somarMatrizesEmCadeia(int quantidadeMatrizes, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO], double resultadoDados[], int *resultadoLinhas, int *resultadoColunas) {
    *resultadoLinhas = vetorLinhas[0];
    *resultadoColunas = vetorColunas[0];

    int indiceLinear = 0;
    while (indiceLinear < (*resultadoLinhas) * (*resultadoColunas)) {
        resultadoDados[indiceLinear] = matrizesDados[0][indiceLinear];
        indiceLinear++;
    }

    int indiceMatriz = 1;
    while (indiceMatriz < quantidadeMatrizes) {
        if (*resultadoLinhas != vetorLinhas[indiceMatriz] || *resultadoColunas != vetorColunas[indiceMatriz]) {
            printf("[Erro] Impossivel somar: A Matriz %d nao possui as mesmas dimensoes da acumulada.\n", indiceMatriz + 1);
            return 0;
        }

        indiceLinear = 0;
        while (indiceLinear < (*resultadoLinhas) * (*resultadoColunas)) {
            resultadoDados[indiceLinear] += matrizesDados[indiceMatriz][indiceLinear];
            indiceLinear++;
        }
        indiceMatriz++;
    }
    return 1;
}

int subtrairMatrizesEmCadeia(int quantidadeMatrizes, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO], double resultadoDados[], int *resultadoLinhas, int *resultadoColunas) {
    *resultadoLinhas = vetorLinhas[0];
    *resultadoColunas = vetorColunas[0];

    int indiceLinear = 0;
    while (indiceLinear < (*resultadoLinhas) * (*resultadoColunas)) {
        resultadoDados[indiceLinear] = matrizesDados[0][indiceLinear];
        indiceLinear++;
    }

    int indiceMatriz = 1;
    while (indiceMatriz < quantidadeMatrizes) {
        if (*resultadoLinhas != vetorLinhas[indiceMatriz] || *resultadoColunas != vetorColunas[indiceMatriz]) {
            printf("[Erro] Impossivel subtrair: A Matriz %d possui dimensoes incompativeis.\n", indiceMatriz + 1);
            return 0;
        }

        indiceLinear = 0;
        while (indiceLinear < (*resultadoLinhas) * (*resultadoColunas)) {
            resultadoDados[indiceLinear] -= matrizesDados[indiceMatriz][indiceLinear];
            indiceLinear++;
        }
        indiceMatriz++;
    }
    return 1;
}

int multiplicarMatrizesEmCadeia(int quantidadeMatrizes, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO], double resultadoDados[], int *resultadoLinhas, int *resultadoColunas) {
    *resultadoLinhas = vetorLinhas[0];
    *resultadoColunas = vetorColunas[0];

    int indiceLinear = 0;
    while (indiceLinear < (*resultadoLinhas) * (*resultadoColunas)) {
        resultadoDados[indiceLinear] = matrizesDados[0][indiceLinear];
        indiceLinear++;
    }

    int indiceMatriz = 1;
    while (indiceMatriz < quantidadeMatrizes) {
        int proximasLinhas = vetorLinhas[indiceMatriz];
        int proximasColunas = vetorColunas[indiceMatriz];

        if (*resultadoColunas != proximasLinhas) {
            printf("[Erro] Impossivel multiplicar: Colunas da matriz anterior (%d) != Linhas da Matriz %d (%d).\n", 
                   *resultadoColunas, indiceMatriz + 1, proximasLinhas);
            return 0;
        }

        double bufferTemporario[TAMANHO_LINEAR_MAXIMO];
        int novasLinhas = *resultadoLinhas;
        int novasColunas = proximasColunas;

        int indiceLinha = 0;
        while (indiceLinha < novasLinhas) {
            int indiceColuna = 0;
            while (indiceColuna < novasColunas) {
                int indiceDestino = indiceLinha * novasColunas + indiceColuna;
                bufferTemporario[indiceDestino] = 0.0;

                int indiceK = 0;
                while (indiceK < *resultadoColunas) {
                    int indiceA = indiceLinha * (*resultadoColunas) + indiceK;
                    int indiceB = indiceK * proximasColunas + indiceColuna;
                    bufferTemporario[indiceDestino] += resultadoDados[indiceA] * matrizesDados[indiceMatriz][indiceB];
                    indiceK++;
                }
                indiceColuna++;
            }
            indiceLinha++;
        }

        *resultadoLinhas = novasLinhas;
        *resultadoColunas = novasColunas;
        indiceLinear = 0;
        while (indiceLinear < (*resultadoLinhas) * (*resultadoColunas)) {
            resultadoDados[indiceLinear] = bufferTemporario[indiceLinear];
            indiceLinear++;
        }
        indiceMatriz++;
    }
    return 1;
}

double calcularDeterminante(int quantidadeLinhas, int quantidadeColunas, double dadosMatriz[]) {
    if (quantidadeLinhas != quantidadeColunas) return 0.0;
    if (quantidadeLinhas == 1) return dadosMatriz[0];
    if (quantidadeLinhas == 2) return (dadosMatriz[0] * dadosMatriz[3]) - (dadosMatriz[1] * dadosMatriz[2]);
    if (quantidadeLinhas == 3) {
        double dp = (dadosMatriz[0]*dadosMatriz[4]*dadosMatriz[8]) + (dadosMatriz[1]*dadosMatriz[5]*dadosMatriz[6]) + (dadosMatriz[2]*dadosMatriz[3]*dadosMatriz[7]);
        double ds = (dadosMatriz[2]*dadosMatriz[4]*dadosMatriz[6]) + (dadosMatriz[0]*dadosMatriz[5]*dadosMatriz[7]) + (dadosMatriz[1]*dadosMatriz[3]*dadosMatriz[8]);
        return dp - ds;
    }
    return 0.0;
}

int calcularInversa(int quantidadeLinhas, int quantidadeColunas, double dadosMatriz[], double inversaDados[]) {
    double determinante = calcularDeterminante(quantidadeLinhas, quantidadeColunas, dadosMatriz);
    if (determinante == 0.0) {
        printf("[Erro] Matriz singular detectada (Determinante = 0). Nao possui inversa.\n");
        return 0;
    }

    if (quantidadeLinhas == 2) {
        inversaDados[0] =  dadosMatriz[3] / determinante;
        inversaDados[1] = -dadosMatriz[1] / determinante;
        inversaDados[2] = -dadosMatriz[2] / determinante;
        inversaDados[3] =  dadosMatriz[0] / determinante;
        return 1;
    }
    if (quantidadeLinhas == 3) {
        double invDet = 1.0 / determinante;
        inversaDados[0] =  (dadosMatriz[4]*dadosMatriz[8] - dadosMatriz[5]*dadosMatriz[7]) * invDet;
        inversaDados[1] = -(dadosMatriz[1]*dadosMatriz[8] - dadosMatriz[2]*dadosMatriz[7]) * invDet;
        inversaDados[2] =  (dadosMatriz[1]*dadosMatriz[5] - dadosMatriz[2]*dadosMatriz[4]) * invDet;
        inversaDados[3] = -(dadosMatriz[3]*dadosMatriz[8] - dadosMatriz[5]*dadosMatriz[6]) * invDet;
        inversaDados[4] =  (dadosMatriz[0]*dadosMatriz[8] - dadosMatriz[2]*dadosMatriz[6]) * invDet;
        inversaDados[5] = -(dadosMatriz[0]*dadosMatriz[5] - dadosMatriz[2]*dadosMatriz[3]) * invDet;
        inversaDados[6] =  (dadosMatriz[3]*dadosMatriz[7] - dadosMatriz[4]*dadosMatriz[6]) * invDet;
        inversaDados[7] = -(dadosMatriz[0]*dadosMatriz[7] - dadosMatriz[1]*dadosMatriz[6]) * invDet;
        inversaDados[8] =  (dadosMatriz[0]*dadosMatriz[4] - dadosMatriz[1]*dadosMatriz[3]) * invDet;
        return 1;
    }
    return 0;
}

int dividirMatrizesEmCadeia(int quantidadeMatrizes, int vetorLinhas[], int vetorColunas[], double matrizesDados[][TAMANHO_LINEAR_MAXIMO], double resultadoDados[], int *resultadoLinhas, int *resultadoColunas) {
    *resultadoLinhas = vetorLinhas[0];
    *resultadoColunas = vetorColunas[0];

    int indiceLinear = 0;
    while (indiceLinear < (*resultadoLinhas) * (*resultadoColunas)) {
        resultadoDados[indiceLinear] = matrizesDados[0][indiceLinear];
        indiceLinear++;
    }

    int indiceMatriz = 1;
    while (indiceMatriz < quantidadeMatrizes) {
        int linhasDivisora = vetorLinhas[indiceMatriz];
        int colunasDivisora = vetorColunas[indiceMatriz];

        if (linhasDivisora != colunasDivisora) {
            printf("[Erro de UX] A Matriz %d nao e quadrada e nao pode ser invertida para divisao.\n", indiceMatriz + 1);
            return 0;
        }

        double inversaDivisora[TAMANHO_LINEAR_MAXIMO];
        if (!calcularInversa(linhasDivisora, colunasDivisora, matrizesDados[indiceMatriz], inversaDivisora)) {
            return 0;
        }

        double matrizTemporariaA[TAMANHO_LINEAR_MAXIMO];
        int linhasTempA = *resultadoLinhas;
        int colunasTempA = *resultadoColunas;
        
        int i = 0;
        while (i < linhasTempA * colunasTempA) {
            matrizTemporariaA[i] = resultadoDados[i];
            i++;
        }

        int tempLinhas[2] = {linhasTempA, linhasDivisora};
        int tempCols[2] = {colunasTempA, colunasDivisora};
        double tempDados[2][TAMANHO_LINEAR_MAXIMO];

        i = 0;
        while (i < linhasTempA * colunasTempA) { tempDados[0][i] = matrizTemporariaA[i]; i++; }
        i = 0;
        while (i < linhasDivisora * colunasDivisora) { tempDados[1][i] = inversaDivisora[i]; i++; }

        if (!multiplicarMatrizesEmCadeia(2, tempLinhas, tempCols, tempDados, resultadoDados, resultadoLinhas, resultadoColunas)) {
            return 0;
        }

        indiceMatriz++;
    }
    return 1;
}

// Operações Específicas entre DUAS Matrizes escolhidas pelo usuário
int somarDuasMatrizes(int linhasA, int colsA, double dadosA[], int linhasB, int colsB, double dadosB[], double resultadoDados[], int *resLinhas, int *resCols) {
    if (linhasA != linhasB || colsA != colsB) {
        printf("[Erro de UX] Dimensoes incompativeis para soma entre as matrizes escolhidas.\n");
        return 0;
    }
    *resLinhas = linhasA;
    *resCols = colsA;
    int i = 0;
    while (i < linhasA * colsA) {
        resultadoDados[i] = dadosA[i] + dadosB[i];
        i++;
    }
    return 1;
}

int subtrairDuasMatrizes(int linhasA, int colsA, double dadosA[], int linhasB, int colsB, double dadosB[], double resultadoDados[], int *resLinhas, int *resCols) {
    if (linhasA != linhasB || colsA != colsB) {
        printf("[Erro de UX] Dimensoes incompativeis para subtracao entre as matrizes escolhidas.\n");
        return 0;
    }
    *resLinhas = linhasA;
    *resCols = colsA;
    int i = 0;
    while (i < linhasA * colsA) {
        resultadoDados[i] = dadosA[i] - dadosB[i];
        i++;
    }
    return 1;
}

int multiplicarDuasMatrizes(int linhasA, int colsA, double dadosA[], int linhasB, int colsB, double dadosB[], double resultadoDados[], int *resLinhas, int *resCols) {
    if (colsA != linhasB) {
        printf("[Erro de UX] Colunas da Matriz A (%d) diferente das Linhas da Matriz B (%d).\n", colsA, linhasB);
        return 0;
    }
    *resLinhas = linhasA;
    *resCols = colsB;
    int i = 0;
    while (i < linhasA) {
        int j = 0;
        while (j < colsB) {
            int dest = i * colsB + j;
            resultadoDados[dest] = 0.0;
            int k = 0;
            while (k < colsA) {
                resultadoDados[dest] += dadosA[i * colsA + k] * dadosB[k * colsB + j];
                k++;
            }
            j++;
        }
        i++;
    }
    return 1;
}

int dividirDuasMatrizes(int linhasA, int colsA, double dadosA[], int linhasB, int colsB, double dadosB[], double resultadoDados[], int *resLinhas, int *resCols) {
    if (linhasB != colsB) {
        printf("[Erro de UX] A matriz divisora precisa ser quadrada para calcular a inversa.\n");
        return 0;
    }
    double inversaB[TAMANHO_LINEAR_MAXIMO];
    if (!calcularInversa(linhasB, colsB, dadosB, inversaB)) {
        return 0;
    }
    return multiplicarDuasMatrizes(linhasA, colsA, dadosA, linhasB, colsB, inversaB, resultadoDados, resLinhas, resCols);
}
