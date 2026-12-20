#ifndef ARCANE_H
#define ARCANE_H

#include <stdint.h>
#include "action.h"

// Function declarations for arcane key processing
void process_left_arcane(keyrecord_t* record);
void process_right_arcane(keyrecord_t* record);
// Call on every key event except the Arcane keys.
void arcane_other_key(keyrecord_t* record);

#endif // ARCANE_H
