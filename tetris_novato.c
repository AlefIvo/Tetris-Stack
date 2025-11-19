#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 5

typedef struct {
    char nome;
    int id;
} Peca;

typedef struct {
    Peca itens[MAX];
    int inicio;
    int fim;
    int total;
} Fila;

int proximoId = 0;

void inicializar(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

int filaCheia(Fila *f) {
    return f->total == MAX;
}

int filaVazia(Fila *f) {
    return f->total == 0;
}

Peca gerarPeca() {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = proximoId++;
    return nova;
}

void inserir(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("Fila cheia!\n");
        return;
    }
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % MAX;
    f->total++;
}

Peca remover(Fila *f) {
    Peca vazia = {'-', -1};
    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return vazia;
    }
    Peca removida = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % MAX;
    f->total--;
    return removida;
}

void mostrar(Fila *f) {
    printf("\nFila de pecas: ");
    for (int i = 0, idx = f->inicio; i < f->total; i++, idx = (idx + 1) % MAX) {
        printf("[%c %d] ", f->itens[idx].nome, f->itens[idx].id);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Fila fila;
    inicializar(&fila);
    
    for (int i = 0; i < MAX; i++) {
        inserir(&fila, gerarPeca());
    }
    
    int opcao;
    printf("=== TETRIS STACK - FILA DE PECAS ===\n");
    
    do {
        mostrar(&fila);
        printf("\n1. Jogar peca (remover)\n");
        printf("2. Inserir nova peca\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1: {
                Peca jogada = remover(&fila);
                if (jogada.id != -1) {
                    printf("Jogou: [%c %d]\n", jogada.nome, jogada.id);
                    inserir(&fila, gerarPeca());
                }
                break;
            }
            case 2:
                inserir(&fila, gerarPeca());
                printf("Nova peca inserida!\n");
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != 0);
    
    return 0;
}