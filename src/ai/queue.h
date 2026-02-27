/*
Skeleton code provided by COMP20003 team
Modifed for solution by Lily Robertson
Code written for A3 Semester 2 2025 for COMP20003 at the University of Melbourne
*/

// header file containing datatype definitions and function protoypes for
// a queue implementation using linked lists

#ifndef QUEUE_H
#define QUEUE_H

#include "gate.h"

///////////////////DATATYPES////////////////

// data structure representing a node
typedef struct node node_t;
struct node {
    gate_t *game_state;
    node_t *next;
};

// data structure representing a queue, uses nodes
typedef struct queue {
    node_t* head;
    node_t* tail;
} queue_t;

///////////////////////////////////////////

/////////////FUNCTION PROTOTYPES///////////

// creates and returns a new node
node_t *create_node(gate_t *game_data);
// creates and returns an empty queue
queue_t *create_queue();
// appends a node to the end of the queue
void enqueue(queue_t *queue, node_t *new_node);
// pops off game_state at the top of the queue and fixes queue
gate_t *dequeue(queue_t *queue);
// frees all memory allocated within the queue
// (nodes and associated gate_t data)
void free_queue(queue_t *queue);

///////////////////////////////////////////
#endif
