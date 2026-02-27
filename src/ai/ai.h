/*
Skeleton code provided by COMP20003 team
Modifed for solution by Lily Robertson
Code written for A3 Semester 2 2025 for COMP20003 at the University of Melbourne
*/
#ifndef __AI__
#define __AI__

#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>

#include "gate.h"

///////////FUNCTION PROTOTYPES///////////
void solve(char const *path);
// attempts to apply an action to a game state, updates game state if possible
// and returns true, returns false and
bool apply_action(gate_t *state, char *move);
// Frees dynamic elements of state data 
// - including unchanging state
void free_state(gate_t* state);
#endif
