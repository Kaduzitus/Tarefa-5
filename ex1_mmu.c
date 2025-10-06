#include <stdio.h>
#include <stdlib.h>

int main() {
    int pagetable[8] = {2, -1, 5, 0, -1, 3, -1, 1}; // tabela de paginas
    const int PAGE_SIZE = 1024; // 1 KB por pagina
    int logical_address;

    printf("=== Exercicio 1: Traducao de enderecos (MMU simplificada) ===\n");
    printf("Tabela de paginas: {2, -1, 5, 0, -1, 3, -1, 1}\n");
    printf("Cada pagina possui 1 KB (1024 bytes)\n\n");

    while (1) {
        printf("Digite um endereco logico (ou -1 para sair): ");

        // valida entrada
        if (scanf("%d", &logical_address) != 1) {
            printf("Entrada invalida! Digite apenas numeros inteiros.\n");
            while (getchar() != '\n'); // limpa buffer
            continue;
        }

        if (logical_address == -1) {
            printf("Encerrando o programa.\n");
            break;
        }

        if (logical_address < 0) {
            printf("Endereco negativo nao permitido.\n\n");
            continue;
        }

        int page_number = logical_address / PAGE_SIZE;
        int offset = logical_address % PAGE_SIZE;

        if (page_number < 0 || page_number >= 8) {
            printf("Endereco fora do espaco de enderecamento (0 a %d).\n\n", 8 * PAGE_SIZE - 1);
            continue;
        }

        int frame_number = pagetable[page_number];

        printf("Endereco logico %d pertence a pagina %d (offset %d)\n",
               logical_address, page_number, offset);

        if (frame_number == -1) {
            printf("-> Page Fault! A pagina %d nao esta carregada na memoria.\n\n", page_number);
        } else {
            int physical_address = frame_number * PAGE_SIZE + offset;
            printf("-> Endereco fisico correspondente: %d (quadro %d)\n\n",
                   physical_address, frame_number);
        }
    }

    return 0;
}
