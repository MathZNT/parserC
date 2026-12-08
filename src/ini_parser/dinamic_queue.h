#ifndef DINAMIC_QUEUE_H_INCLUDED
#define DINAMIC_QUEUE_H_INCLUDED

/* fila que armazena ponteiros opacos */
typedef void* queue;


/* cria e retorna uma fila dinâmica */
queue createQueue(void);

/* adiciona elemento no final da fila (FIFO) */
void enqueue(queue q, void* element);


/* retira o elemento do inicio da fila (FIFO)*/
void* dequeue(queue q);


/* verifica se a pilha esta vazia, retorna 1 se estiver vazia e 0 se não estiver vazia */
int queueIsEmpty(queue q);

/* libera a memoria alocada pela fila passada como parâmetro */
void killQueue(queue q);

#endif