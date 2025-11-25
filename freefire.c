#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 20


//STRUCT
typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;


//Tópicos
void bubbleSortNome(Componente v[], int n, long *comparacoes);
void insertionSortTipo(Componente v[], int n, long *comparacoes);
void selectionSortPrioridade(Componente v[], int n, long *comparacoes);
int buscaBinariaPorNome(Componente v[], int n, char chave[], long *comparacoes);
void mostrarComponentes(Componente v[], int n);
void limparBuffer();


//Ordenar por nome
void bubbleSortNome(Componente v[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            (*comparacoes)++;
            if (strcmp(v[j].nome, v[j + 1].nome) > 0) {
                Componente temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
}


//Ordenar por tipo
void insertionSortTipo(Componente v[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 1; i < n; i++) {
        Componente key = v[i];
        int j = i - 1;

        while (j >= 0 && strcmp(v[j].tipo, key.tipo) > 0) {
            (*comparacoes)++;
            v[j + 1] = v[j];
            j--;
        }
        (*comparacoes)++;
        v[j + 1] = key;
    }
}


//Ordena por prioridade
void selectionSortPrioridade(Componente v[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            (*comparacoes)++;
            if (v[j].prioridade < v[min].prioridade) {
                min = j;
            }
        }
        Componente temp = v[i];
        v[i] = v[min];
        v[min] = temp;
    }
}


//Busca binária
int buscaBinariaPorNome(Componente v[], int n, char chave[], long *comparacoes) {
    int inicio = 0, fim = n - 1;
    *comparacoes = 0;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        (*comparacoes)++;

        int cmp = strcmp(v[meio].nome, chave);

        if (cmp == 0)
            return meio;
        else if (cmp < 0)
            inicio = meio + 1;
        else
            fim = meio - 1;
    }

    return -1;
}


//Mostar componentes
void mostrarComponentes(Componente v[], int n) {
    printf("\n===== COMPONENTES DA TORRE =====\n");
    for (int i = 0; i < n; i++) {
        printf("%d) Nome: %-20s | Tipo: %-15s | Prioridade: %d\n",
               i+1, v[i].nome, v[i].tipo, v[i].prioridade);
    }
    printf("================================\n");
}


//Limpar buffer
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


//Main
int main() {
    Componente componentes[MAX];
    int n, escolha;
    long comparacoes;
    clock_t inicio, fim;
    double tempo;

    printf("===== TORRE DE FUGA - FREEFIRE MODE =====\n");
    printf("Quantos componentes deseja cadastrar? (max 20): ");
    scanf("%d", &n);
    limparBuffer();

    if (n < 1 || n > MAX) {
        printf("Quantidade invalida.\n");
        return 0;
    }

    // CADASTRO DOS COMPONENTES
    for (int i = 0; i < n; i++) {
        printf("\nComponente %d\n", i + 1);

        printf("Nome: ");
        fgets(componentes[i].nome, 30, stdin);
        componentes[i].nome[strcspn(componentes[i].nome, "\n")] = 0;

        printf("Tipo: ");
        fgets(componentes[i].tipo, 20, stdin);
        componentes[i].tipo[strcspn(componentes[i].tipo, "\n")] = 0;

        printf("Prioridade (1 a 10): ");
        scanf("%d", &componentes[i].prioridade);
        limparBuffer();
    }

    while (1) {
        printf("\n===== MENU =====\n");
        printf("1 - Ordenar por NOME (Bubble Sort)\n");
        printf("2 - Ordenar por TIPO (Insertion Sort)\n");
        printf("3 - Ordenar por PRIORIDADE (Selection Sort)\n");
        printf("4 - Buscar componente-chave por nome (apenas após opção 1)\n");
        printf("5 - Mostrar componentes\n");
        printf("6 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &escolha);
        limparBuffer();

        if (escolha == 6) break;

        switch (escolha) {

            case 1:
                inicio = clock();
                bubbleSortNome(componentes, n, &comparacoes);
                fim = clock();
                tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

                printf("\nBubble Sort concluído!\n");
                printf("Comparações: %ld\n", comparacoes);
                printf("Tempo: %.6fs\n", tempo);
                break;

            case 2:
                inicio = clock();
                insertionSortTipo(componentes, n, &comparacoes);
                fim = clock();
                tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

                printf("\nInsertion Sort concluído!\n");
                printf("Comparações: %ld\n", comparacoes);
                printf("Tempo: %.6fs\n", tempo);
                break;

            case 3:
                inicio = clock();
                selectionSortPrioridade(componentes, n, &comparacoes);
                fim = clock();
                tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

                printf("\nSelection Sort concluído!\n");
                printf("Comparações: %ld\n", comparacoes);
                printf("Tempo: %.6fs\n", tempo);
                break;

            case 4: {
                char chave[30];
                printf("Digite o nome do componente-chave: ");
                fgets(chave, 30, stdin);
                chave[strcspn(chave, "\n")] = 0;

                int pos = buscaBinariaPorNome(componentes, n, chave, &comparacoes);

                if (pos != -1) {
                    printf("\n>>> COMPONENTE ENCONTRADO!\n");
                    printf("Nome: %s | Tipo: %s | Prioridade: %d\n",
                           componentes[pos].nome,
                           componentes[pos].tipo,
                           componentes[pos].prioridade);
                } else {
                    printf("\n>>> Componente NÃO encontrado!\n");
                }

                printf("Comparações realizadas: %ld\n", comparacoes);
                break;
            }

            case 5:
                mostrarComponentes(componentes, n);
                break;

            default:
                printf("Opcao invalida!\n");
        }
    }

    printf("\nJogo finalizado! Boa sorte na fuga!\n");
    return 0;
}
