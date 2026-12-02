#ifndef circular_queue_h
#define circular_queue_h
typedef struct queue {
    char **items;
    int maxsize;
    int front;
    int rear;
    int size;
} t_queue;


t_queue* newQueue(int size);
int size(t_queue *queue);
int isEmpty(t_queue *queue);
char* front(t_queue *queue);
char* rear(t_queue *queue);
int enqueue(t_queue *queue, char *x);
int dequeue(t_queue *queue, char *x);
void printQueue(t_queue *queue);
void destroyQueue(t_queue *queue);

#endif