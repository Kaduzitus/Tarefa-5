#include <stdio.h>

#define HOLES 5      // quantidade de buracos de memoria
#define REQUESTS 4   // quantidade de blocos a serem alocados

// ---------------------------------------------------------
// Funcao: First Fit
// Percorre os buracos e escolhe o primeiro que couber o bloco
// ---------------------------------------------------------
void firstFit(int holes[], int requests[]) {
    int mem[HOLES];
    for (int i = 0; i < HOLES; i++)
        mem[i] = holes[i]; // copia o estado inicial dos buracos

    printf("\n=== Estrategia: First Fit ===\n\n");

    for (int i = 0; i < REQUESTS; i++) {
        int allocated = 0;

        // tenta alocar o bloco no primeiro buraco que caiba
        for (int j = 0; j < HOLES; j++) {
            if (mem[j] >= requests[i]) {
                printf("Bloco %d (%d KB) alocado no buraco %d (%d KB)\n",
                       i + 1, requests[i], j + 1, mem[j]);
                mem[j] -= requests[i]; // reduz o espaco livre
                allocated = 1;
                break;
            }
        }

        // caso nao tenha encontrado buraco
        if (!allocated)
            printf("Bloco %d (%d KB) NAO alocado (sem espaco suficiente)\n",
                   i + 1, requests[i]);
        printf("\n");
    }

    // mostra o estado final dos buracos
    printf("Espaco restante apos First Fit:\n");
    for (int i = 0; i < HOLES; i++)
        printf("Buraco %d: %d KB livres\n", i + 1, mem[i]);
    printf("\n");
}

// ---------------------------------------------------------
// Funcao: Best Fit
// Escolhe o MENOR buraco que caiba o bloco (minimizando sobra)
// ---------------------------------------------------------
void bestFit(int holes[], int requests[]) {
    int mem[HOLES];
    for (int i = 0; i < HOLES; i++)
        mem[i] = holes[i]; // copia o estado inicial dos buracos

    printf("\n=== Estrategia: Best Fit ===\n\n");

    for (int i = 0; i < REQUESTS; i++) {
        int bestIndex = -1;

        // busca o menor buraco que caiba o bloco
        for (int j = 0; j < HOLES; j++) {
            if (mem[j] >= requests[i]) {
                if (bestIndex == -1 || mem[j] < mem[bestIndex])
                    bestIndex = j;
            }
        }

        if (bestIndex != -1) {
            printf("Bloco %d (%d KB) alocado no buraco %d (%d KB)\n",
                   i + 1, requests[i], bestIndex + 1, mem[bestIndex]);
            mem[bestIndex] -= requests[i];
        } else {
            printf("Bloco %d (%d KB) NAO alocado (sem espaco suficiente)\n",
                   i + 1, requests[i]);
        }
        printf("\n");
    }

    // mostra o estado final dos buracos
    printf("Espaco restante apos Best Fit:\n");
    for (int i = 0; i < HOLES; i++)
        printf("Buraco %d: %d KB livres\n", i + 1, mem[i]);
    printf("\n");
}

// ---------------------------------------------------------
// Funcao principal
// ---------------------------------------------------------
int main() {
    int holes[HOLES] = {100, 500, 200, 300, 600};   // buracos disponiveis
    int requests[REQUESTS] = {212, 417, 112, 426};  // blocos a serem alocados

    printf("=== Exercicio 3: Estrategias de alocacao de memoria ===\n");

    // executa as duas estrategias para comparacao
    firstFit(holes, requests);
    bestFit(holes, requests);

    return 0;
}
