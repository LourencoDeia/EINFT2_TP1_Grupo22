#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

Lista* criarNo(char nome[]) {
    Lista *novo = (Lista*) malloc(sizeof(Lista));
    if (!novo) {
        return NULL;
    }
    strcpy(novo->nome_da_crianca, nome);
    novo->prox = NULL;
    novo->ant = NULL;
    return novo;
}

Lista* inserirInicio(Lista *l, char nome[]) {
    Lista *novo = criarNo(nome);
    if (!novo) {
        return l;
    }
    if (!l) {
        novo->prox = novo;
        novo->ant = novo;
        l = novo;
    } else {
        novo->prox = l;
        novo->ant = l->ant;
        l->ant->prox = novo;
        l->ant = novo;
        l = novo;
    }
    return l;
}

Lista* inserirFim(Lista *l, char nome[]) {
    Lista *novo = criarNo(nome);
    if (!novo) {
        return l;
    }
    if (!l) {
        novo->prox = novo;
        novo->ant = novo;
        l = novo;
    } else {
        novo->ant = l->ant;
        novo->prox = l;

        l->ant->prox = novo;
        l->ant = novo;
    }
    return l;
}

Lista* removerNo(Lista *l, Lista *no) {
    if (!l || !no) {
        return l;
    }
    if (l == no && l->prox == l) {
        free(no);
        return NULL;
    }
    no->ant->prox = no->prox;
    no->prox->ant = no->ant;
    if (l == no) {
        l = no->prox;
    }
    free(no);
    return l;
}

void imprimir(Lista *l) {
    if (!l) {
        printf("Lista vazia!\n");
        return;
    }
    Lista *aux = l;
    do {
        printf("%s\n", aux->nome_da_crianca);
        aux = aux->prox;
    } while (aux != l);
}

void libertarLista(Lista *l) {
    if (!l) {
        return;
    }
    Lista *atual = l->prox;
    while (atual != l) {
        Lista *seguinte = atual->prox;
        free(atual);
        atual = seguinte;
    }
    free(l);
}

Lista* jogar(Lista *l) {
    if (!l) {
        printf("Lista vazia!\n");
        return l;
    }
    if (l->prox == l) {
        printf("Vencedor: %s\n", l->nome_da_crianca);
        return l;
    }
    Lista *atual = l;
    int numero;
    int sentido = 1;
    while (l->prox != l) {
        if (sentido == 1) {
            printf("\nSentido: HORARIO\n");
        } else {
            printf("\nSentido: ANTI-HORARIO\n");
        }
        printf("Digite o numero sorteado: ");
        scanf("%d", &numero);
        if (numero <= 0) {
            printf("Numero invalido! Tente novamente.\n");
            continue;
        }
        for (int i = 1; i < numero; i++) {

            if (sentido == 1) {
                atual = atual->prox;
            } else {
                atual = atual->ant;
            }
        }
        printf("Crianca eliminada: %s\n",
               atual->nome_da_crianca);

        Lista *seguinte = atual->prox;
        Lista *anterior = atual->ant;
        l = removerNo(l, atual);
        printf("\nCriancas restantes:\n");
        imprimir(l);
        sentido = sentido * -1;
        if (sentido == 1) {
            atual = seguinte;
        } else {
            atual = anterior;
        }
    }
    printf("\n===== FIM DO JOGO =====\n");
    printf("Vencedor: %s\n", l->nome_da_crianca);
    return l;
}

