#include <stdio.h>
#include <stdlib.h>
#include "dinamic_queue.h"

typedef struct Node{
    void* element;
    struct Node* next;
}Node;

struct queue{
    Node* start;
    Node* end;
};

queue createQueue(void){
    struct queue* f = (struct queue*)malloc(sizeof(struct queue));

    if(f != NULL){
        f->start = NULL;
        f->end = NULL;
    }
    return f;
}

void enqueue(queue q, void* element){
    struct queue* f = (struct queue*)q;

    Node* new = (Node*)malloc(sizeof(Node));
    if(new == NULL) return;

    new->element = element;
    new->next = NULL;

    if(queueIsEmpty(f)){
        f->start = new;
        f->end = new;
    } else {
        f->end->next = new;
        f->end = new;
    }
}

void* dequeue(queue q){
    struct queue* f = (struct queue*)q;

    if(queueIsEmpty(f)){
        return NULL;
    } else {
        Node* temp = f->start;
        f->start = f->start->next;

        if(queueIsEmpty(f)){
            f->end = NULL;
        }

        void* e = temp->element;
        free(temp);
        return e;
    }
}

int queueIsEmpty(queue q){
    struct queue* f = (struct queue*)q;

    if(f->start == NULL){
        return 1;
    } else {
        return 0;
    }
}

void killQueue(queue q){
    struct queue* f = (struct queue*)q;

    while(!queueIsEmpty(f)){
        Node* aux = f->start;
        f->start = f->start->next;
        free(aux);
    }
    f->end = NULL;
    free(f);
}