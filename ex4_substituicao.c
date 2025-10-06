#include <stdio.h>

#define FRAMES 3   // quantidade de quadros na memoria
#define SEQ 12     // quantidade de referencias

// Sequencia de acessos a paginas
int pages[SEQ] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3};

// ---------------------------------------------------------
// Funcao: search
// Verifica se uma pagina ja esta presente nos quadros
// ---------------------------------------------------------
int search(int frame[], int page) {
    for (int i = 0; i < FRAMES; i++)
        if (frame[i] == page)
            return 1; // pagina encontrada
    return 0; // pagina nao encontrada
}

// ---------------------------------------------------------
// Algoritmo FIFO (First In, First Out)
// A pagina mais antiga eh a primeira a ser substituida
// ---------------------------------------------------------
void FIFO() {
    int frame[FRAMES];
    int index = 0, faults = 0;

    // Inicializa os quadros vazios
    for (int i = 0; i < FRAMES; i++)
        frame[i] = -1;

    printf("\n=== Algoritmo FIFO ===\n\n");

    // Processa cada referencia da sequencia
    for (int i = 0; i < SEQ; i++) {
        if (!search(frame, pages[i])) {      // page fault
            frame[index] = pages[i];         // substitui pagina antiga
            index = (index + 1) % FRAMES;    // avanca circularmente
            faults++;
        }

        // Mostra o estado atual dos quadros
        printf("Referencia %2d -> [", pages[i]);
        for (int j = 0; j < FRAMES; j++)
            printf("%2d ", frame[j]);
        printf("]\n");
    }

    printf("\nTotal de page faults (FIFO): %d\n\n", faults);
}

// ---------------------------------------------------------
// Algoritmo LRU (Least Recently Used)
// Substitui a pagina menos recentemente utilizada
// ---------------------------------------------------------
void LRU() {
    int frame[FRAMES];
    int recent[FRAMES];
    int time = 0, faults = 0;

    // Inicializa os quadros e tempos
    for (int i = 0; i < FRAMES; i++) {
        frame[i] = -1;
        recent[i] = 0;
    }

    printf("\n=== Algoritmo LRU ===\n\n");

    // Processa cada referencia
    for (int i = 0; i < SEQ; i++) {
        int page = pages[i];
        int found = 0;

        // Verifica se a pagina ja esta nos quadros
        for (int j = 0; j < FRAMES; j++) {
            if (frame[j] == page) {
                found = 1;
                recent[j] = ++time; // atualiza tempo de uso
                break;
            }
        }

        // Se nao encontrada, substitui a menos usada
        if (!found) {
            int lru = 0;
            for (int j = 1; j < FRAMES; j++)
                if (recent[j] < recent[lru])
                    lru = j;

            frame[lru] = page;
            recent[lru] = ++time;
            faults++;
        }

        // Exibe o estado atual dos quadros
        printf("Referencia %2d -> [", page);
        for (int j = 0; j < FRAMES; j++)
            printf("%2d ", frame[j]);
        printf("]\n");
    }

    printf("\nTotal de page faults (LRU): %d\n\n", faults);
}

// ---------------------------------------------------------
// Funcao principal
// ---------------------------------------------------------
int main() {
    printf("=== Exercicio 4: Substituicao de Paginas ===\n");

    FIFO(); // executa simulacao FIFO
    LRU();  // executa simulacao LRU

    return 0;
}
