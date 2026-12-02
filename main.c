#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"


void chamarCliente(t_queue *geral, t_queue *prioridade, char atendidos[][30], int *totalAtendidos, int *atendidosPrio) {
    char nome[30];

    if (!isEmpty(prioridade) && *atendidosPrio < 3) {
        dequeue(prioridade, nome);
        (*atendidosPrio)++;
    } else if (!isEmpty(geral)) {
        dequeue(geral, nome);
        *atendidosPrio = 0;
    } else if (!isEmpty(prioridade)) {
        dequeue(prioridade, nome);
        (*atendidosPrio)++;
    } else {
        return;
    }

    strcpy(atendidos[*totalAtendidos], nome);
    (*totalAtendidos)++;
}

void caixaBanco(t_queue *geral, t_queue *prioridade) {
    char comando;
    char nome[30];

    char atendidos[30][30];
    int totalAtendidos = 0;
    int atendidosPrio = 0;

    do {
        scanf(" %c", &comando);
        switch (comando) {
            case 'g':
                scanf(" %s", nome);
                enqueue(geral, nome);
                break;
            case 'p':
                scanf(" %s", nome);
                enqueue(prioridade, nome);
                break;
            case 's':
                if (totalAtendidos < 30) chamarCliente(geral, prioridade, atendidos, &totalAtendidos, &atendidosPrio);
                break;
            case 'f':
                break;
            default:
                printf("Comando invalido\n");
                break;
        }
    } while (comando != 'f');

    for (int i = 0; i < totalAtendidos; i++) {
        printf("%s\n", atendidos[i]);
    }
}

int main() {
    t_queue *geral = newQueue(15);
    t_queue *prioridade = newQueue(15);

    caixaBanco(geral, prioridade);

    free(geral);
    free(prioridade);
    return 0;
}