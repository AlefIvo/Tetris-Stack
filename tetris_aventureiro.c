#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5
#define MAX_PILHA 3

typedef struct {
    char nome;
    int id;
} Peca;

typedef struct {
    Peca itens[MAX_FILA];
    int inicio, fim, total;
} Fila;

typedef struct {
    Peca itens[MAX_PILHA];
    int topo;
} Pilha;

int proximoId = 0;

void inicializarFila(Fila *f) {
    f->inicio = f->fim = f->total = 0;
}

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

Peca gerarPeca() {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova = {tipos[rand() % 4], proximoId++};
    return nova;
}

void inserirFila(Fila *f, Peca p) {
    if (f->total < MAX_FILA) {
        f->itens[f->fim] = p;
        f->fim = (f->fim + 1) % MAX_FILA;
        f->total++;
    }
}

Peca removerFila(Fila *f) {
    Peca vazia = {'-', -1};
    if (f->total == 0) return vazia;
    Peca removida = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_FILA;
    f->total--;
    return removida;
}

void push(Pilha *p, Peca peca) {
    if (p->topo < MAX_PILHA - 1) {
        p->itens[++p->topo] = peca;
    } else {
        printf("Pilha cheia!\n");
    }
}

Peca pop(Pilha *p) {
    Peca vazia = {'-', -1};
    if (p->topo >= 0) {
        return p->itens[p->topo--];
    }
    return vazia;
}

void mostrarEstado(Fila *f, Pilha *p) {
    printf("\nFila: ");
    for (int i = 0, idx = f->inicio; i < f->total; i++, idx = (idx + 1) % MAX_FILA) {
        printf("[%c %d] ", f->itens[idx].nome, f->itens[idx].id);
    }
    
    printf("\nPilha (topo->base): ");
    for (int i = p->topo; i >= 0; i--) {
        printf("[%c %d] ", p->itens[i].nome, p->itens[i].id);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Fila fila;
    Pilha pilha;
    
    inicializarFila(&fila);
    inicializarPilha(&pilha);
    
    for (int i = 0; i < MAX_FILA; i++) {
        inserirFila(&fila, gerarPeca());
    }
    
    int opcao;
    printf("=== TETRIS STACK - FILA E PILHA ===\n");
    
    do {
        mostrarEstado(&fila, &pilha);
        printf("\n1. Jogar peca\n");
        printf("2. Reservar peca\n");
        printf("3. Usar peca reservada\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1: {
                Peca jogada = removerFila(&fila);
                if (jogada.id != -1) {
                    printf("Jogou: [%c %d]\n", jogada.nome, jogada.id);
                    inserirFila(&fila, gerarPeca());
                }
                break;
            }
            case 2: {
                Peca reservada = removerFila(&fila);
                if (reservada.id != -1) {
                    push(&pilha, reservada);
                    printf("Reservou: [%c %d]\n", reservada.nome, reservada.id);
                    inserirFila(&fila, gerarPeca());
                }
                break;
            }
            case 3: {
                Peca usada = pop(&pilha);
                if (usada.id != -1) {
                    printf("Usou da reserva: [%c %d]\n", usada.nome, usada.id);
                } else {
                    printf("Pilha vazia!\n");
                }
                break;
            }
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != 0);
    
    return 0;
}