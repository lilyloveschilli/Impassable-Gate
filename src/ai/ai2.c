/*
Skeleton code provided by COMP20003 team
Modifed for solution by Lily Robertson
Code written for A3 Semester 2 2025 for COMP20003 at the University of Melbourne
*/

// the code for algorithm 2
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#include "ai.h"
#include "radix.h"
#include "utils.h"
#include "queue.h"

#define DEBUG 0

#define UP 'u'
#define DOWN 'd'
#define LEFT 'l'
#define RIGHT 'r'
#define NUM_DIRECTIONS 4
#define MOVE_SIZE 3
#define PIECE 0
#define DIRECTION 1
#define NULL_BYTE 2

char directions[] = {UP, DOWN, LEFT, RIGHT};
char invertedDirections[] = {DOWN, UP, RIGHT, LEFT};
char pieceNames[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

/**
 * Given a game state, work out the number of bytes required to store the state.
*/
int getPackedSize(gate_t *gate);

/**
 * Store state of puzzle in map.
*/
void packMap(gate_t *gate, unsigned char *packedMap);

/**
 * Check if the given state is in a won state.
 */
bool winning_state(gate_t gate);

// takes a gate state as input and returns a duplicated state
gate_t* duplicate_state(gate_t* gate) {
	gate_t* duplicate = (gate_t*)malloc(sizeof(gate_t));

	// Created with help of ChatGPT (to explain what was meant by given hint)
	// Prompt used "How would you interpret this comment in a codebase
	// Hint: copy the src state as well as the dynamically allocated map and solution"
	
	// copies over ints/arrays, only need to manually copy strings now
	*duplicate = *gate; 

	duplicate->buffer = strdup(gate->buffer);
	
	// copy over solution string
	if (gate->soln != NULL) {
		duplicate->soln = strdup(gate->soln);
	} else {
		duplicate->soln = malloc(sizeof(char));
		duplicate->soln[0] = '\0'; 
	}
	

	// copy 2D array map/map_save
	duplicate->map = malloc(gate->lines * sizeof(char *));
	duplicate->map_save = malloc(gate->lines * sizeof(char *));
	for (int i = 0; i < gate->lines; i++) {
		duplicate->map[i] = strdup(gate->map[i]);
		duplicate->map_save[i] = strdup(gate->map_save[i]);
	}

	return duplicate;

}

/**
 * Without lightweight states, the second argument (gate_t* initial_state) may not be required.
 * Its use is up to your decision.
 */
 // same as free_initial_state at the moment
void free_state(gate_t* state) {
	/*
	Hint:
	Free all of:
	dynamically allocated map strings
	dynamically allocated map string pointers
	solution string
	state
	*/
	
	// free all dynamically allocated strings
	free(state->buffer);
	
	// solution string exists, safe to free
	if (state->soln != NULL) {
		free(state->soln);
	}
	
	// free 2D array map and map_save
	for (int i = 0; i < state->lines; i++) {
		free(state->map[i]);
		free(state->map_save[i]);
	}
	free(state->map);
	free(state->map_save);
	
	// free remaining data/pointer
	free(state);
}


// Frees dynamic elements of initial state data 
// - including unchanging state.
void free_initial_state(gate_t *init_data) {
	/*
	Hint:
	Unchanging state:
	buffer
	map_save
	*/
	// free all dynamically allocated strings
	free(init_data->buffer);

	// solution string exists, safe to free
	if (init_data->soln != NULL) {
		free(init_data->soln);
	}

	// free 2D array map and map_save
	for (int i = 0; i < init_data->lines; i++) {
		free(init_data->map[i]);
		free(init_data->map_save[i]);
	}
	free(init_data->map);
	free(init_data->map_save);
}

// Algorithm 2: Find a solution by exploring unseen paths
void find_solution(gate_t* init_data) {
	/* Location for packedMap. */
	int packedBytes = getPackedSize(init_data);
	unsigned char *packedMap = (unsigned char *) calloc(packedBytes, sizeof(unsigned char));
	assert(packedMap);

	// begin with solutions set to empty
	init_data->soln = malloc(sizeof(char));
	init_data->soln[0] = '\0'; 
	char *soln = NULL;

	bool has_won = false;
	int dequeued = 0;
	int enqueued = 0;
	int duplicatedNodes = 0;
	
	double start = now();
	double elapsed;
	gate_t *current_state = NULL;
	
	// Algorithm 1 is a width n + 1 search (need to change for other algorithms)
	int w = init_data->num_pieces + 1;

	// create the starting node from inital game state
	// copy initial state for starting node
	gate_t* starting_state = duplicate_state(init_data);
	node_t *starting_node = create_node(starting_state);

	// create empty queue
	queue_t *queue = create_queue();
	// add starting node to queue
	enqueue(queue, starting_node);

	// initalise Radix Tree for duplicate detection
	int height = init_data->lines; // height is number of rows
	int width = init_data->num_chars_map/init_data->lines; // width is number of columns (num_chars/lines)
	struct radixTree *tree = getNewRadixTree(init_data->num_pieces, height, width);

	// while queue is not empty, run the algorithm
	while (queue->head != NULL) { 
		// deqeue head
		current_state = dequeue(queue);	
		dequeued += 1;

		// check if we have a solution
		has_won = winning_state(*current_state);

		// this state is a solution
		if (has_won) {
			// copy solution and exit algorithm
			soln = strdup(current_state->soln);
			break;
		}
		
		// no current solution so generate every possible unseen move and add to queue
		for (int i = 0; i < current_state->num_pieces; i++) { // for every piece
			for (int j = 0; j < NUM_DIRECTIONS; j++) { // for every possible direction
				// build move instruction string from combination of direction/piece
				char move[MOVE_SIZE];
				move[PIECE] = pieceNames[i]; // ith piece 
				move[DIRECTION] = directions[j]; // jth direction from {up, down, left, right}
				move[NULL_BYTE] = '\0';
				
				// create a new game state and apply the move to it
				gate_t *new_state = duplicate_state(current_state);
				duplicatedNodes += 1;
				bool piece_moved = apply_action(new_state, move);
				
				// attemped move was invalid, free new state and continue algorithm
				if (!piece_moved) { 
					free_state(new_state);
					continue;
				}

				// decide if this state has been seen before (i.e. is a new state) through the use of a radix tree
				// converts the map into a list of atoms (bit-packed)
				packMap(new_state, packedMap);

				// current state has already been seen
				if (checkPresent(tree, packedMap, new_state->num_pieces) == PRESENT) {
					free_state(new_state);
					continue;
				}

				// state has not been seen before, update solution and insert state into radix tree
				insertRadixTree(tree, packedMap, new_state->num_pieces);

				// update the solution stored in new_state
				new_state->soln = realloc(new_state->soln, strlen(new_state->soln) + strlen(move) + 1);
				strcat(new_state->soln, move);

				// move was successful, create a node for new_state and add to queue
				node_t *new_node = create_node(new_state);
				enqueue(queue, new_node);
				enqueued += 1;
			}
		}	
		
		// iteration complete, free game state associated with dequeued node
		free_state(current_state);
		current_state = NULL;
	}
	
	free_queue(queue);

	/* Output statistics */
	// need these statistics for every algorithm on every test_puzzle
	elapsed = now() - start;
	printf("Solution path: ");
	printf("%s\n", soln);
	printf("Execution time: %lf\n", elapsed);
	printf("Expanded nodes: %d\n", dequeued);
	printf("Generated nodes: %d\n", enqueued);
	printf("Duplicated nodes: %d\n", duplicatedNodes);
	int memoryUsage = 0;
	// Algorithm 2: Memory usage
	memoryUsage += queryRadixMemoryUsage(tree);

	printf("Auxiliary memory usage (bytes): %d\n", memoryUsage);
	printf("Number of pieces in the puzzle: %d\n", init_data->num_pieces);
	printf("Number of steps in solution: %ld\n", strlen(soln)/2);
	
	int emptySpaces = 0;
	int rows = current_state->lines; // height is number of rows
	int columns = current_state->num_chars_map/init_data->lines; // width is number of columns (num_chars/lines)
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < columns; j++) {
			// space is empty
			if (current_state->map[i][j] == ' ') {
				emptySpaces += 1;
			}	
		}
	}
	
	printf("Number of empty spaces: %d\n", emptySpaces);
	printf("Solved by IW(%d)\n", w);
	printf("Number of nodes expanded per second: %lf\n", (dequeued + 1) / elapsed);

	
	
	/* Free associated memory. */
	if(packedMap) {
		free(packedMap);
	}	

	freeRadixTree(tree);

	free(soln);

	// free current_state if not done so already
	if (current_state) {
		free_state(current_state);
	}
	/* Free initial map. */
	free_initial_state(init_data);
}

// attempts to apply an action to a game state, updates game state if possible
// and returns true, if not possible returns false
bool apply_action(gate_t *state, char *move) {
	// save old piece location for comparison
	int old_piece_x = state->piece_x[move[PIECE] - '0'];
	int old_piece_y = state->piece_y[move[PIECE] - '0'];
	// apply the move to the game state
	*state = move_location(*state, move[PIECE], move[DIRECTION]); 
	// move is a success if piece_x and piece_y have changed
	bool success = ((old_piece_x != state->piece_x[move[PIECE] - '0']) || (old_piece_y != state->piece_y[move[PIECE] - '0']));
	
	return success;
}

/**
 * Given a game state, work out the number of bytes required to store the state.
*/
int getPackedSize(gate_t *gate) {
	int pBits = calcBits(gate->num_pieces);
    int hBits = calcBits(gate->lines);
    int wBits = calcBits(gate->num_chars_map / gate->lines);
    int atomSize = pBits + hBits + wBits;
	int bitCount = atomSize * gate->num_pieces;
	return bitCount;
}

/**
 * Store state of puzzle in map.
*/
void packMap(gate_t *gate, unsigned char *packedMap) {
	int pBits = calcBits(gate->num_pieces);
    int hBits = calcBits(gate->lines);
    int wBits = calcBits(gate->num_chars_map / gate->lines);
	int bitIdx = 0;
	for(int i = 0; i < gate->num_pieces; i++) {
		for(int j = 0; j < pBits; j++) {
			if(((i >> j) & 1) == 1) {
				bitOn( packedMap, bitIdx );
			} else {
				bitOff( packedMap, bitIdx );
			}
			bitIdx++;
		}
		for(int j = 0; j < hBits; j++) {
			if(((gate->piece_y[i] >> j) & 1) == 1) {
				bitOn( packedMap, bitIdx );
			} else {
				bitOff( packedMap, bitIdx );
			}
			bitIdx++;
		}
		for(int j = 0; j < wBits; j++) {
			if(((gate->piece_x[i] >> j) & 1) == 1) {
				bitOn( packedMap, bitIdx );
			} else {
				bitOff( packedMap, bitIdx );
			}
			bitIdx++;
		}
	}
}

/**
 * Check if the given state is in a won state.
 */
bool winning_state(gate_t gate) {
	for (int i = 0; i < gate.lines; i++) {
		for (int j = 0; gate.map_save[i][j] != '\0'; j++) {
			if (gate.map[i][j] == 'G' || (gate.map[i][j] >= 'I' && gate.map[i][j] <= 'Q')) {
				return false;
			}
		}
	}
	return true;
}

void solve(char const *path)
{
	/**
	 * Load Map
	*/
	gate_t gate = make_map(path, gate);
	
	/**
	 * Verify map is valid
	*/
	map_check(gate);

	/**
	 * Locate player x, y position
	*/
	gate = find_player(gate);

	/**
	 * Locate each piece.
	*/
	gate = find_pieces(gate);
	
	gate.base_path = path;

	find_solution(&gate);

}
