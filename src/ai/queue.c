/*
Skeleton code provided by COMP20003 team
Modifed for solution by Lily Robertson
Code written for A3 Semester 2 2025 for COMP20003 at the University of Melbourne
*/

#include <stdlib.h>
#include <assert.h>

#include "queue.h"
#include "ai.h"

// creates and returns a new node
node_t *create_node(gate_t *game_data) {
    node_t *new_node = malloc(sizeof(node_t));
    assert(new_node);
    new_node->game_state = game_data;
    new_node->next = NULL;

    return new_node;
}

// creates and returns an empty queue
queue_t *create_queue() {
    queue_t *new_queue = malloc(sizeof(queue_t));
    assert(new_queue);
    new_queue->head = NULL;
    new_queue->tail = NULL;

    return new_queue;
}



// adds a node to the end of the queue
void enqueue(queue_t *queue, node_t *new_node) {
    if (queue->tail == NULL) { // queue is empty
        queue->head = new_node;
        queue->tail = new_node;
        return;
    }

    // otherwise queue has a least one element, append node to tail
    // and link old tail to new tail
    queue->tail->next = new_node;
    queue->tail = new_node;
}

// pops off game_state at the top of the queue and fixes queue
gate_t *dequeue(queue_t *queue) {
    if (queue->head == NULL) {
        return NULL;
    }
    
    // save old head
    node_t *temp = queue->head;

    // save data inside node
    gate_t *data = temp->game_state;

    // update head to next in queue
    queue->head = temp->next;

    if (queue->head == NULL) { // queue is now empty
        queue->tail = NULL;
    }

    // free memory associated with popped node
    free(temp);

    return data;
}

// frees all memory allocated within the queue
// (nodes and associated gate_t data)
void free_queue(queue_t *queue) {
    gate_t *current_state = NULL;
    
    while (queue->head != NULL) {
        current_state = dequeue(queue);
        free_state(current_state);
    }

    free(queue);
}




