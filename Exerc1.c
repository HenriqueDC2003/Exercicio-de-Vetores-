#include <stdlib.h>
#include <time.h>

// ====================================================================
// Nomes dos integrantes do grupo:
// - Henrique Duarte Corrêa, Guilherme Henrique dos Santos Noronha
// ====================================================================

/**
 * @brief Ordena um vetor de inteiros usando o algoritmo Bubble Sort.
 * * @param vetor O ponteiro para o vetor a ser ordenado.
 * @param tamanho O número de elementos no vetor.
 */
void bubbleSort(int *vetor, int tamanho) {
    int i, j, temp;
    for (i = 0; i < tamanho - 1; i++) {
        for (j = 0; j < tamanho - i - 1; j++) {
            if (vetor[j] > vetor[j+1]) {
                temp = vetor[j];
                vetor[j] = vetor[j+1];
                vetor[j+1] = temp;
            }
        }
    }
}


int main (){
    int *vet;
    int tam=0, i;
    int valor_busca;
    int comparacoes_linear = 0;
    int comparacoes_binaria = 0;
    int encontrado = 0;
    clock_t inicio_t, fim_t;

    printf ("Quantos elementos voce deseja no vetor?\n");
    scanf("%d", &tam);
    if (tam <= 0) {
        printf("ERRO: O tamanho do vetor tem que ser um numero positivo.\n");
        return(1);
    }

    vet = (int *) malloc (tam * sizeof(int));
    if (vet == NULL){
        printf("ERRO na alocacao de memoria para %d elementos.\n", tam);
        return(2);
    }

    // Preenche o vetor com valores pares de forma não ordenada
    for (i=0; i<tam; i++) {
        vet[i] = (tam - i) * 2;
    }

    printf("\nVetor de %d elementos criado e preenchido.\n", tam);
    printf("Digite o valor que deseja encontrar (use um numero par): ");
    scanf("%d", &valor_busca);

    // --------------------------------------------------------------------
    // A) Busca no vetor desordenado (Busca Linear)
    // --------------------------------------------------------------------
    printf("\n--- Parte A: Busca em Vetor Desordenado ---\n");
    
    for (i = 0; i < tam; i++) {
        comparacoes_linear++; 
        if (vet[i] == valor_busca) {
            encontrado = 1;
            break; 
        }
    }

    if (encontrado) {
        printf("Valor %d ENCONTRADO na posicao %d.\n", valor_busca, i);
    } else {
        printf("Valor %d NAO ENCONTRADO no vetor desordenado.\n", valor_busca);
    }
    printf("Total de comparacoes (Busca Linear): %d\n", comparacoes_linear);


    // --------------------------------------------------------------------
    // B) Ordenação e nova busca no vetor ordenado
    // --------------------------------------------------------------------
    printf("\n--- Parte B: Ordenando o Vetor e Refazendo a Busca ---\n");
    printf("Iniciando a ordenacao do vetor (Bubble Sort)... ");

    inicio_t = clock(); 
    bubbleSort(vet, tam);
    fim_t = clock(); 

    double tempo_total = ((double)(fim_t - inicio_t)) / CLOCKS_PER_SEC;
    printf("Vetor ordenado com sucesso!\n");
    printf("Tempo gasto na ordenacao: %f segundos.\n", tempo_total);

    encontrado = 0;
    int inicio = 0;
    int fim = tam - 1;
    int meio;

    while (inicio <= fim) {
        meio = inicio + (fim - inicio) / 2; 
        comparacoes_binaria++; 

        if (vet[meio] == valor_busca) {
            encontrado = 1;
            break;
        } else if (vet[meio] < valor_busca) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    
    if (encontrado) {
        printf("Valor %d ENCONTRADO na posicao %d (apos ordenacao).\n", valor_busca, meio);
    } else {
        printf("Valor %d NAO ENCONTRADO no vetor ordenado.\n", valor_busca);
    }
    printf("Total de comparacoes (Busca Binaria): %d\n", comparacoes_binaria);

    free(vet);

    return 0;
}

/*
==================================================================================================
== RELATÓRIO DE DESEMPENHO E RESPOSTAS ÀS QUESTÕES
==================================================================================================

Aqui estão as respostas às questões propostas, baseadas na execução e na teoria da computação.

--------------------------------------------------------------------------------------------------
1. Quantos testes serão feitos para descobrir que um valor não existe no caso da versão A?
--------------------------------------------------------------------------------------------------

No caso da versão A, que utiliza uma **Busca Linear** em um vetor desordenado, para ter a certeza
de que um valor NÃO existe, o algoritmo precisa percorrer o vetor INTEIRO. Ele compara o valor 
buscado com cada um dos elementos, do primeiro ao último.

Portanto, o número de testes (comparações) será sempre igual ao tamanho do vetor (tam).

* Se o vetor tem 100 elementos, serão feitas 100 comparações.
* Se o vetor tem 10.000 elementos, serão feitas 10.000 comparações.

A complexidade deste algoritmo é **O(N)**, onde N é o tamanho do vetor. Isso significa que o 
número de operações cresce de forma linear com o aumento do número de elementos.

--------------------------------------------------------------------------------------------------
2. E no caso da B? Mudou alguma coisa?
--------------------------------------------------------------------------------------------------

Sim, mudou drasticamente. No caso da versão B, após a ordenação, utilizamos a **Busca Binária**. 
Este algoritmo é muito mais eficiente. Ele funciona da seguinte forma:

1.  Compara o valor buscado com o elemento do meio do vetor.
2.  Se o valor for igual, ele foi encontrado.
3.  Se o valor buscado for MENOR, ele descarta a metade SUPERIOR do vetor e repete o processo na metade inferior.
4.  Se o valor buscado for MAIOR, ele descarta a metade INFERIOR e repete o processo na metade superior.

A cada comparação, o espaço de busca é reduzido pela metade. Para descobrir que um valor não existe,
o algoritmo continua dividindo o vetor até que não reste mais nenhum elemento para verificar.

O número de testes é logarítmico. A fórmula aproximada para o número máximo de comparações é log₂(tam).

* Se o vetor tem 100 elementos, serão feitas no máximo ~7 comparações (pois 2^7 = 128).
* Se o vetor tem 10.000 elementos, serão feitas no máximo ~14 comparações (pois 2^14 = 16384).

A complexidade deste algoritmo é **O(log N)**. A diferença de desempenho em relação à busca linear é 
gigantesca, especialmente para vetores grandes.

--------------------------------------------------------------------------------------------------
3. Percebe alguma lentidão no algoritmo à medida que o tamanho do vetor aumenta? 
   Tente com 100, 1000, 5000, 10 mil...
--------------------------------------------------------------------------------------------------

Sim, a lentidão é muito perceptível, mas não está onde a maioria dos iniciantes espera.

* **Busca Linear (Parte A):** Para 10.000 ou até 100.000 elementos, essa busca é muito rápida, quase instantânea. Embora seja menos eficiente em teoria, os computadores modernos executam milhões de comparações por segundo.

* **Busca Binária (Parte B):** Esta busca é ainda mais rápida, e a diferença de tempo entre procurar em 100 ou 100.000 elementos é praticamente imperceptível para um ser humano.

* **O VERDADEIRO VILÃO - A ORDENAÇÃO:** A parte do código que apresenta uma lentidão extrema com o aumento do vetor é a função de ordenação **`bubbleSort`**. 
    Este algoritmo tem uma complexidade de **O(N²)**. Isso significa que se você dobrar o tamanho do vetor, o tempo de execução será quadruplicado.

    - **100 elementos:** Instantâneo.
    - **1.000 elementos:** Instantâneo.
    - **5.000 elementos:** Pode levar uma fração de segundo.
    - **10.000 elementos:** Já se nota um pequeno atraso (talvez < 1 segundo).
    - **50.000 elementos:** O atraso é significativo, podendo levar vários segundos.
    - **100.000 elementos:** Pode levar dezenas de segundos ou até mais, dependendo do hardware.

**Conclusão do Teste de Desempenho:**
A grande lição deste exercício é que o custo de **preparar os dados (ordenar)** pode ser muito maior do que o custo de **operar sobre eles (buscar)**. Se a busca for realizada muitas vezes no mesmo conjunto de dados, o tempo gasto para ordená-lo uma única vez é um investimento que se paga rapidamente com a velocidade da busca binária. No entanto, o algoritmo de ordenação escolhido é crucial. Algoritmos mais eficientes como Quick Sort ou Merge Sort (com complexidade O(N log N)) teriam um desempenho muito superior ao Bubble Sort para grandes volumes de dados.

*/
