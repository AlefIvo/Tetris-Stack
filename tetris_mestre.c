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
    return (Peca){tipos[rand() % 4], proximoId++};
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
    }
}

Peca pop(Pilha *p) {
    return (p->topo >= 0) ? p->itens[p->topo--] : (Peca){'-', -1};
}

void trocarUma(Fila *f, Pilha *p) {
    if (f->total > 0 && p->topo >= 0) {
        Peca temp = removerFila(f);
        Peca topo = pop(p);
        push(p, temp);
        inserirFila(f, topo);
        printf("Troca realizada!\n");
    } else {
        printf("Impossivel trocar!\n");
    }
}

void trocarTres(Fila *f, Pilha *p) {
    if (f->total >= 3 && p->topo >= 2) {
        Peca filaTemp[3], pilhaTemp[3];
        
        for (int i = 0; i < 3; i++) {
            filaTemp[i] = removerFila(f);
        }
        for (int i = 0; i < 3; i++) {
            pilhaTemp[i] = pop(p);
        }
        
        for (int i = 0; i < 3; i++) {
            push(p, filaTemp[i]);
        }
        for (int i = 0; i < 3; i++) {
            inserirFila(f, pilhaTemp[i]);
        }
        
        printf("Troca multipla realizada!\n");
    } else {
        printf("Necessario 3 pecas em cada estrutura!\n");
    }
}

void mostrar(Fila *f, Pilha *p) {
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
    printf("=== TETRIS STACK - TROCA DE PECAS ===\n");
    
    do {
        mostrar(&fila, &pilha);
        printf("\n1. Jogar peca\n");
        printf("2. Reservar peca\n");
        printf("3. Usar peca reservada\n");
        printf("4. Trocar 1 peca (fila <-> pilha)\n");
        printf("5. Trocar 3 pecas (fila <-> pilha)\n");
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
                    printf("Usou: [%c %d]\n", usada.nome, usada.id);
                }
                break;
            }
            case 4:
                trocarUma(&fila, &pilha);
                break;
            case 5:
                trocarTres(&fila, &pilha);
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