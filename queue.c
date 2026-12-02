#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"

t_queue* newQueue(int size){
    t_queue *queue = malloc(sizeof(t_queue));
    if(queue==NULL){
        return NULL;
    }

    queue->items = malloc(size * sizeof(char*));
    queue->size = 0;
    queue->maxsize = size;
    queue->rear = -1;
    queue->front = 0;
    return queue;
}

int size(t_queue* queue){
    return queue->size;
}

int isEmpty(t_queue* queue){
    return (queue->size == 0 || queue == NULL);
}

char* front(t_queue* queue){
    if (isEmpty(queue)) return NULL;
    return queue->items[queue->front];
}

char* rear(t_queue* queue){
    if (isEmpty(queue)) return NULL;
    return queue->items[queue->rear];
}

int enqueue(t_queue *queue, char *x) {
    if (queue == NULL || x == NULL) return 0;
    if (queue->size == queue->maxsize) return 0;

    char *copia = malloc((strlen(x) + 1) * sizeof(char));
    if (copia == NULL) return 0;

    strcpy(copia, x);
    queue->rear = (queue->rear + 1) % queue->maxsize;
    queue->items[queue->rear] = copia;
    queue->size++;
    return 1;
}

int dequeue(t_queue *queue, char *x) {
    if (isEmpty(queue) || x == NULL) return 0;

    strcpy(x, queue->items[queue->front]);
    free(queue->items[queue->front]);
    queue->front = (queue->front + 1) % queue->maxsize;
    queue->size--;
    return 1;
}

void printQueue(t_queue *queue) {
    if (isEmpty(queue)) return;

    printf("Queue: ");
    int index = queue->front;

    for (int i = 0; i < queue->size; i++) {
        printf("%s ", queue->items[index]);
        index = (index + 1) % queue->maxsize;
    }

    printf("\n");
}

void destroyQueue(t_queue *queue) {
    if (queue == NULL) return;

    while (!isEmpty(queue)) {
        free(queue->items[queue->front]);
        queue->front = (queue->front + 1) % queue->maxsize;
        queue->size--;
    }
    free(queue->items);
    free(queue);
}