#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "../huff_tree/huff_tree.h"

Queue *create_queue(int size){
    Queue *q;
    q = (Queue*) malloc(sizeof(Queue));
    
    if (q != NULL){
        q->info = (NodeTree**) malloc(size *sizeof(NodeTree*));
    if(q->info != NULL){
        q->front = 0;
        q->rear = -1;
        q->size = 0;
        q->capacity = size;
        return q;
    }
    } else
    return NULL;
}

int enqueue(Queue *queue, NodeTree *elem){
    queue->rear++; // a fila anda
    queue->info[queue->rear] = elem;
    queue->size++;
    return 1;
}

NodeTree *dequeue(Queue *queue){
    NodeTree *firstElem = queue->info[queue->front++];
    queue->size--; // a fila reduz 
    return firstElem;
}

Queue *free_queue(Queue *queue){
    free(queue->info); //adicao do free(queue->info) para evitar memory leak, 1. devolvo o "galpão"
    free(queue); // 2. devolvo o "armario"
    return NULL;
}