#ifndef AUTO_UNCOVERER_H
#define AUTO_UNCOVERER_H

#include "board.h"

typedef struct AutoUncoverer AutoUncoverer;

/* Creates an auto-uncoverer with an empty line. Returns NULL if there is no memory. Owner: Arthur */
AutoUncoverer *auto_uncoverer_create(void);

/* Frees the auto-uncoverer. Does nothing if uncoverer is NULL. Owner: Arthur */
void auto_uncoverer_destroy(AutoUncoverer *uncoverer);

/* Starts at (row, col), a tile with 0 mines around it, and uncovers all
   connected tiles without mines. Skips flagged tiles. Owner: Arthur */
void auto_uncoverer_run(AutoUncoverer *uncoverer, Board *board, int row, int col);

#endif
