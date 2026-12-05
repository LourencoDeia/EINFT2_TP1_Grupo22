
#ifndef LISTA_H
#define LISTA_H

typedef struct lista {
    char nome_da_crianca[50];
    struct lista *prox;
    struct lista *ant;
} Lista;

Lista* criarNo(char nome[]);
Lista* inserirInicio(Lista *l, char nome[]);
Lista* inserirFim(Lista *l, char nome[]);
Lista* removerNo(Lista *l, Lista *no);
void imprimir(Lista *l);
void libertarLista(Lista *l);
Lista* jogar(Lista *l);

#endif
