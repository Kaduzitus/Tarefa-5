#include <stdio.h>
#include <stdlib.h>

// Variaveis globais
int global_inicializada = 10;   // DATA: variavel global com valor inicial
int global_nao_inicializada;    // BSS: variavel global sem valor inicial

int main() {
    // STACK: variavel local
    int local = 5;

    // HEAP: alocacao dinamica de memoria
    int *heap = malloc(sizeof(int));
    *heap = 99;

    printf("=== Exercicio 2: Estrutura de memoria do processo ===\n\n");

    // Cabecalho da tabela
    printf("Segmento | Variavel                     | Endereco\n");
    printf("----------------------------------------------------------\n");

    // Exibe os enderecos de cada tipo de variavel
    printf("DATA     | global_inicializada          | %p\n\n", (void*)&global_inicializada);
    printf("BSS      | global_nao_inicializada      | %p\n\n", (void*)&global_nao_inicializada);
    printf("HEAP     | *heap (alocacao dinamica)    | %p\n\n", (void*)heap);
    printf("STACK    | local                         | %p\n\n", (void*)&local);

    printf("----------------------------------------------------------\n\n");

    // Libera a memoria alocada no HEAP
    free(heap);

    return 0;
}
