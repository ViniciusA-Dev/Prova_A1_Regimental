#include <stdio.h>
#include "calculos.h"

int main() {
    int vetorLinhas[MAX_MATRIZES];
    int vetorColunas[MAX_MATRIZES];
    double matrizesDados[MAX_MATRIZES][TAMANHO_LINEAR_MAXIMO];
    
    int quantidadeMatrizes = 0;
    int opcaoMenu = 0;

    printf("========================================================\n");
    printf("         CALCULADORA DE MATRIZES                        \n");
    printf("========================================================\n");

    do {
        printf("Quantas matrizes deseja cadastrar no sistema (2 a %d)? ", MAX_MATRIZES);
        scanf("%d", &quantidadeMatrizes);

        if (quantidadeMatrizes < 2 || quantidadeMatrizes > MAX_MATRIZES) {
            printf("[Aviso] Por favor, informe um valor entre 2 e %d.\n\n", MAX_MATRIZES);
        }
    } while (quantidadeMatrizes < 2 || quantidadeMatrizes > MAX_MATRIZES);

    // Cadastro 
    int indiceCadastro = 0;
    while (indiceCadastro < quantidadeMatrizes) {
        printf("\n--- Etapa de Cadastro: Matriz %d de %d ---\n", indiceCadastro + 1, quantidadeMatrizes);
        lerMatriz(indiceCadastro, vetorLinhas, vetorColunas, matrizesDados);
        indiceCadastro++;
    }

    // Menu Interativo Principal 
    do {
        printf("\n======================= MENU PRINCIPAL =======================\n");
        printf(" [1] Exibir todas as matrizes cadastradas\n");
        printf(" [2] Operacoes em cadeia com TODAS as matrizes (A + B + C...)\n");
        printf(" [3] Escolher 2 matrizes especificas para calcular\n");
        printf(" [0] Sair do programa\n");
        printf("==============================================================\n");
        printf("Digite a opcao desejada: ");
        scanf("%d", &opcaoMenu);

        if (opcaoMenu == 1) {
            int i = 0;
            while (i < quantidadeMatrizes) {
                exibirMatriz(i + 1, vetorLinhas[i], vetorColunas[i], matrizesDados[i]);
                i++;
            }
        } 
        else if (opcaoMenu == 2) {
            int subOpcao;
            printf("\n--- Menu de Operacoes em Cadeia ---\n");
            printf(" 1. Adicao (A + B + ...)\n");
            printf(" 2. Subtracao (A - B - ...)\n");
            printf(" 3. Multiplicacao (A * B * ...)\n");
            printf(" 4. Divisao (A * B^-1 * ...)\n");
            printf("Escolha a operacao: ");
            scanf("%d", &subOpcao);

            double resultadoDados[TAMANHO_LINEAR_MAXIMO];
            int resLinhas = 0, resCols = 0;
            int sucesso = 0;

            if (subOpcao == 1) sucesso = somarMatrizesEmCadeia(quantidadeMatrizes, vetorLinhas, vetorColunas, matrizesDados, resultadoDados, &resLinhas, &resCols);
            else if (subOpcao == 2) sucesso = subtrairMatrizesEmCadeia(quantidadeMatrizes, vetorLinhas, vetorColunas, matrizesDados, resultadoDados, &resLinhas, &resCols);
            else if (subOpcao == 3) sucesso = multiplicarMatrizesEmCadeia(quantidadeMatrizes, vetorLinhas, vetorColunas, matrizesDados, resultadoDados, &resLinhas, &resCols);
            else if (subOpcao == 4) sucesso = dividirMatrizesEmCadeia(quantidadeMatrizes, vetorLinhas, vetorColunas, matrizesDados, resultadoDados, &resLinhas, &resCols);
            else printf("[Erro] Opcao desconhecida.\n");

            if (sucesso) {
                exibirMatriz(0, resLinhas, resCols, resultadoDados);
            }
        } 
        else if (opcaoMenu == 3) {
            int idxA, idxB, subOpcao;
            printf("\n--- Selecao Manual de Duas Matrizes ---\n");
            printf("Matrizes disponiveis para escolha: 1 ate %d\n", quantidadeMatrizes);
            printf("Digite o numero da Primeira Matriz (A): ");
            scanf("%d", &idxA);
            printf("Digite o numero da Segunda Matriz (B): ");
            scanf("%d", &idxB);

            if (idxA < 1 || idxA > quantidadeMatrizes || idxB < 1 || idxB > quantidadeMatrizes) {
                printf("[Erro de UX] Uma ou ambas as matrizes selecionadas nao existem!\n");
            } else {
                printf("\nEscolha a operacao entre a Matriz %d e Matriz %d:\n", idxA, idxB);
                printf(" 1. Adicao (A + B)\n");
                printf(" 2. Subtracao (A - B)\n");
                printf(" 3. Multiplicacao (A * B)\n");
                printf(" 4. Divisao (A / B = A * B^-1)\n");
                printf("Escolha: ");
                scanf("%d", &subOpcao);

                double resultadoDados[TAMANHO_LINEAR_MAXIMO];
                int resLinhas = 0, resCols = 0;
                int sucesso = 0;

                int posA = idxA - 1;
                int posB = idxB - 1;

                if (subOpcao == 1) sucesso = somarDuasMatrizes(vetorLinhas[posA], vetorColunas[posA], matrizesDados[posA], vetorLinhas[posB], vetorColunas[posB], matrizesDados[posB], resultadoDados, &resLinhas, &resCols);
                else if (subOpcao == 2) sucesso = subtrairDuasMatrizes(vetorLinhas[posA], vetorColunas[posA], matrizesDados[posA], vetorLinhas[posB], vetorColunas[posB], matrizesDados[posB], resultadoDados, &resLinhas, &resCols);
                else if (subOpcao == 3) sucesso = multiplicarDuasMatrizes(vetorLinhas[posA], vetorColunas[posA], matrizesDados[posA], vetorLinhas[posB], vetorColunas[posB], matrizesDados[posB], resultadoDados, &resLinhas, &resCols);
                else if (subOpcao == 4) sucesso = dividirDuasMatrizes(vetorLinhas[posA], vetorColunas[posA], matrizesDados[posA], vetorLinhas[posB], vetorColunas[posB], matrizesDados[posB], resultadoDados, &resLinhas, &resCols);
                else printf("[Erro] Opcao invalida.\n");

                if (sucesso) {
                    exibirMatriz(0, resLinhas, resCols, resultadoDados);
                }
            }
        } 
        else if (opcaoMenu == 0) {
            printf("\nEncerrando a aplicacao. Obrigado por utilizar!\n");
        } 
        else {
            printf("\n[Erro] Opcao invalida. Escolha um numero valido no menu.\n");
        }

    } while (opcaoMenu != 0);

    return 0;
}
