# Sistema de Calculadora de Matrizes em C

**Aluno:** Vinícius Alves  
**Disciplina:** Algoritmos e Pensamento Computacional  

---

## Estrutura de Pastas do Projeto

O repositório está organizado de forma modular, separando a documentação principal dos arquivos de código-fonte:

```text

├── codigo/
|      ├── main.c
|      ├── calculos.c
|      └── calculos.h
└── README.txt
```

---

## Objetivo do Programa

O objetivo deste projeto é desenvolver uma **Calculadora de Matrizes em Linguagem C**, capaz de cadastrar múltiplas matrizes com dimensões personalizadas e executar operações matemáticas fundamentais e avançadas entre elas (Adição, Subtração, Multiplicação e Divisão Matricial via Inversa). O sistema visa oferecer uma interface interativa via terminal com foco na experiência do usuário (UX), validação contínua de dimensões e tratamento de restrições matemáticas.

---

## Descrição do Funcionamento

A aplicação foi estruturada de forma modular em três arquivos (`calculos.h`, `calculos.c` e `main.c`), operando em um laço de repetição contínuo (`do-while`) que apresenta um menu interativo até que o usuário opte por encerrar o sistema (`0`).

Para garantir a **estabilidade, precisão e conformidade** com os requisitos:
- **Armazenamento Linear sem struct:** As matrizes são armazenadas em vetores unidimensionais mapeados matematicamente (`linha * total_colunas + coluna`), utilizando exclusivamente estruturas de repetição com incremento (`++`).
- **Validação Dimensional e Matemática:** O sistema bloqueia automaticamente operações inválidas antes da execução, alertando o usuário caso tente somar/subtrair matrizes de ordens diferentes, multiplicar matrizes onde o número de colunas da primeira difere das linhas da segunda, ou dividir por matrizes não quadradas ou singulares (determinante igual a zero).
- **Flexibilidade de Cálculo:** Permite tanto operações sequenciais em cadeia com todas as matrizes cadastradas quanto a escolha manual de duas matrizes específicas para o cálculo.

### Adendo Técnico: Uso de Ponteiros (*)
Como a linguagem C permite que uma função retorne apenas um único valor diretamente através do comando `return`, a utilização de **ponteiros (passagem por referência)** foi uma adição indispensável na arquitetura deste projeto. Como o sistema não utiliza `struct` para agrupar os dados, os ponteiros (`*resultadoLinhas` e `*resultadoColunas`, além da referência aos vetores de dados) permitem que as funções matemáticas atualizem diretamente na memória as novas dimensões e os valores da matriz resultante lá na função `main()`, mantendo os dados das matrizes originais intactos para futuras operações.

---

## Relação das Funções Implementadas

O sistema é dividido em responsabilidades específicas distribuídas entre os arquivos do diretório `codigo/`:

| Função | Arquivo | Descrição |
| :--- | :---: | :--- |
| **`lerMatriz`** | `calculos.c` | Solicita e valida as dimensões (linhas e colunas) e preenche os elementos da matriz. |
| **`exibirMatriz`** | `calculos.c` | Formata e imprime a matriz no terminal respeitando a organização de linhas e colunas. |
| **`somarMatrizesEmCadeia`** | `calculos.c` | Realiza a adição sequencial ($A + B + C...$) validando a igualdade das dimensões. |
| **`subtrairMatrizesEmCadeia`** | `calculos.c` | Realiza a subtração sequencial ($A - B - C...$) validando a igualdade das dimensões. |
| **`multiplicarMatrizesEmCadeia`** | `calculos.c` | Executa a multiplicação matricial sequencial respeitando a regra de colunas de $A$ = linhas de $B$. |
| **`dividirMatrizesEmCadeia`** | `calculos.c` | Executa a divisão matricial ($A \times B^{-1}$) da esquerda para a direita. |
| **`somarDuasMatrizes`** | `calculos.c` | Realiza a soma pontual entre duas matrizes específicas escolhidas pelo usuário. |
| **`subtrairDuasMatrizes`** | `calculos.c` | Realiza a subtração pontual entre duas matrizes específicas escolhidas pelo usuário. |
| **`multiplicarDuasMatrizes`** | `calculos.c` | Realiza a multiplicação pontual entre duas matrizes específicas escolhidas pelo usuário. |
| **`dividirDuasMatrizes`** | `calculos.c` | Realiza a divisão pontual ($A \times B^{-1}$) entre duas matrizes escolhidas pelo usuário. |
| **`calcularDeterminante`** | `calculos.c` | Calcula o determinante de matrizes quadradas (1x1, 2x2 e 3x3 via Regra de Sarrus). |
| **`calcularInversa`** | `calculos.c` | Calcula a matriz inversa e identifica matrizes singulares ($\det = 0$). |

---

## Como Compilar e Executar o Código

### Opção 1: Execução Local na Máquina (Via Terminal / GCC)

1. Certifique-se de ter um compilador C instalado (como o **GCC** no Windows via MinGW ou no Linux).
2. Abra o terminal e acesse a pasta `codigo` onde os arquivos-fonte estão localizados:
   ```bash
   cd codigo
   ```
3. Compile todos os arquivos `.c` juntos para gerar o executável:
   ```bash
   gcc -Wall -Wextra main.c calculos.c -o calculadora_matrizes
   ```
4. Execute o programa gerado:
   - **No Windows:**
     ```bash
     calculadora_matrizes.exe
     ```
   - **No Linux / macOS:**
     ```bash
     ./calculadora_matrizes
     ```

---

### Opção 2: Execução no Compilador Online (OnlineGDB)

Como o projeto é modularizado em múltiplos arquivos, siga os passos abaixo para rodar no [OnlineGDB](https://www.onlinegdb.com/online_c_compiler):

1. Acesse o site do **OnlineGDB** e selecione a linguagem **C** no canto superior direito.
2. Apague o código padrão que vem no arquivo `main.c` e cole o conteúdo do nosso arquivo **`codigo/main.c`**.
3. Clique no ícone de **Novo Arquivo** (`New File` - ícone de folha com um `+` no menu superior esquerdo do editor) e crie o arquivo chamado **`calculos.h`**. Cole o conteúdo de `codigo/calculos.h` nele.
4. Clique novamente em **Novo Arquivo** (`New File`), crie o arquivo chamado **`calculos.c`** e cole o conteúdo de `codigo/calculos.c` nele.
5. Certifique-se de que as três abas (`main.c`, `calculos.h` e `calculos.c`) estão abertas no projeto e clique em **Run** (ou pressione **F9**) para compilar e executar.

---
# O que cada pasta faz?
 > `main.c` - Responsavel por ter pele menu ele que destina o que cada função deve fazer pelo entrada do usuário.
 > `calculo.h` - Fica a estrutura das funções e o seus tipos característicos, mas sem os cálculos das funções, e como um deifinição pra pras pastas intenderem a ligação das funções.   
 > `calculos.c` - Aqui e onde fica todos os cálculos das funções e responsável por toda a logica das e script das funções.  
---
## Exemplo de Utilização

```text
========================================================
         CALCULADORA DE MATRIZES PROFISSIONAL           
========================================================
Quantas matrizes deseja cadastrar no sistema (2 a 5)? 2

--- Etapa de Cadastro: Matriz 1 de 2 ---
-> Informe a quantidade de linhas da Matriz 1 (1 a 5): 2
-> Informe a quantidade de colunas da Matriz 1 (1 a 5): 2

[Preencha os elementos da Matriz 1]
  Elemento [0][0]: 4
  Elemento [0][1]: 2
  Elemento [1][0]: 1
  Elemento [1][1]: 3

--- Etapa de Cadastro: Matriz 2 de 2 ---
-> Informe a quantidade de linhas da Matriz 2 (1 a 5): 2
-> Informe a quantidade de colunas da Matriz 2 (1 a 5): 2

[Preencha os elementos da Matriz 2]
  Elemento [0][0]: 2
  Elemento [0][1]: 0
  Elemento [1][0]: 0
  Elemento [1][1]: 2

======================= MENU PRINCIPAL =======================
 [1] Exibir todas as matrizes cadastradas
 [2] Operacoes em cadeia com TODAS as matrizes (A + B + C...)
 [3] Escolher 2 matrizes especificas para calcular
 [0] Sair do programa
==============================================================
Digite a opcao desejada: 3

--- Selecao Manual de Duas Matrizes ---
Matrizes disponiveis para escolha: 1 ate 2
Digite o numero da Primeira Matriz (A): 1
Digite o numero da Segunda Matriz (B): 2

Escolha a operacao entre a Matriz 1 e Matriz 2:
 1. Adicao (A + B)
 2. Subtracao (A - B)
 3. Multiplicacao (A * B)
 4. Divisao (A / B = A * B^-1)
Escolha: 4

--- Matriz Resultado (2x2) ---
 |     2.00     1.00  |
 |     0.50     1.50  |
```
