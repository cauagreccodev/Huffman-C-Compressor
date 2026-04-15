#ifndef QUEUE_H //aqui iremos fazer uma priority queue 
#define QUEUE_H //fila para guardarmos uma "caixinha" da nossa huff_tree

#define MAX 100

#include "../huff_tree/huff_tree.h"

typedef struct {
    int front; //inicio
    
    int rear; //final
    
    int size;
    
    int capacity;
    
    NodeTree **info; //um * pois e um array, outro * pois e um ponteiro
} Queue; //mudamos a info pois o que sai primeiro e aquele com a MENOR FREQUENCIA

Queue *create_queue (int size);

int enqueue(Queue *queue, NodeTree *elem); //pegamos elem da huff_tree

NodeTree *dequeue(Queue *queue); //menor frequencia da arvore

Queue *free_queue(Queue *queue); 

#endif

