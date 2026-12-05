
#include <stdio.h>
#include <string.h>
#include "lista.h"

int main() {
    Lista *l = NULL;
    int opcao;
    char nome[50];
    do {
        printf("\n===== JOGO DO BUM =====\n");
        printf("1 - Inserir no inicio\n");
        printf("2 - Inserir no final\n");
        printf("3 - Remover crianca\n");
        printf("4 - Imprimir criancas\n");
        printf("5 - Jogar BUM\n");
        printf("6 - Eliminar jogo e sair\n");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();
        switch (opcao) {
            case 1:
                printf("Nome da crianca: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = '\0';
                l = inserirInicio(l, nome);
                break;
            case 2:
                printf("Nome da crianca: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = '\0';
                l = inserirFim(l, nome);
                break;
            case 3: {
                if (!l) {
                    printf("Lista vazia!\n");
                    break;
                }
                printf("Nome da crianca a remover: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = '\0';
                Lista *aux = l;
                int encontrado = 0;
                do {
                    if (strcmp(aux->nome_da_crianca, nome) == 0) {
                        l = removerNo(l, aux);
                        encontrado = 1;
                        break;
                    }
                    aux = aux->prox;
                } while (aux != l);
                if (encontrado) {
                    printf("Crianca removida com sucesso!\n");
                } else {
                    printf("Crianca nao encontrada!\n");
                }
                break;
            }
            case 4:
                imprimir(l);
                break;
            case 5:
                if (!l) {
                    printf("Adicione criancas primeiro!\n");
                } else {
                    l = jogar(l);
                }
                break;
            case 6:
                libertarLista(l);
                l = NULL;
                printf("Jogo eliminado. Ate a proxima!\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 6);
    return 0;
}
