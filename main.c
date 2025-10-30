#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

// constantes para limitar o tamanho do nome do pedido e qtd max de pedido na fila
#define TAM_NOME 50
#define TAM_FILA 100

// com o typedef struct criamos as estruturas de pedido e a fila
typedef struct {
    int id;
    char nome[TAM_NOME];
} Pedido;

typedef struct {
    Pedido pedidos[TAM_FILA];
    int inicio;
    int fim;
} Fila;

// Inicializa a fila
void inicializarFila(Fila *fila) {
    fila->inicio = 0;
    fila->fim = 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *fila) {
    return (fila->fim == TAM_FILA);
}

// Verifica se a fila está vazia
int filaVazia(Fila *fila) {
    return (fila->inicio == fila->fim);
}

// Adiciona um pedido à fila
void enqueue(Fila *fila, Pedido pedido) {
    if (filaCheia(fila)) {
        printf("Fila cheia! Não é possível adicionar mais pedidos.\n");
        return;
    }
    fila->pedidos[fila->fim] = pedido;
    fila->fim++;
    printf("Pedido adicionado com sucesso!\n");
}

// Remove o pedido mais antigo da fila
void dequeue(Fila *fila) {
    if (filaVazia(fila)) {
        printf("Fila vazia! Não há pedidos para processar.\n");
        return;
    }
    printf("Pedido processado: #%d - %s\n", fila->pedidos[fila->inicio].id, fila->pedidos[fila->inicio].nome);
    fila->inicio++;
}

// Exibe todos os pedidos da fila
void exibirFila(Fila *fila) {
    if (filaVazia(fila)) {
        printf("Fila vazia!\n");
        return;
    }
    printf("Pedidos na fila:\n");
    for (int i = fila->inicio; i < fila->fim; i++) {
        printf("  #%d - %s\n", fila->pedidos[i].id, fila->pedidos[i].nome);
    }
}

int main() {
    setlocale(LC_ALL, "Portuguese");
    Fila fila;
    inicializarFila(&fila);
    int opcao, proximoId = 1;
    Pedido pedido;

    do {
        printf("\n===== Menu =====\n");
        printf("1. Adicionar novo pedido\n");
        printf("2. Processar pedido mais antigo\n");
        printf("3. Exibir todos os pedidos\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar(); // Limpar buffer

        switch (opcao) {
            case 1:
                printf("Nome do pedido: ");
                fgets(pedido.nome, TAM_NOME, stdin);
                pedido.nome[strcspn(pedido.nome, "\n")] = '\0'; // Remove o \n
                pedido.id = proximoId++;
                enqueue(&fila, pedido);
                break;
            case 2:
                dequeue(&fila);
                break;
            case 3:
                exibirFila(&fila);
                break;
            case 0:
                printf("Programa encerrado.\n");
                break;
            default:
                printf("Opção inválida!\n");
        }
    } while (opcao != 0);

    return 0;
}
