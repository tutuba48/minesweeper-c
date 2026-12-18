#include <stdlib.h>
#include "auto_uncoverer.h"

/* Private: only used inside auto_uncoverer.c, so it is not in the header */
typedef struct {
    int row; /* row of the tile */
    int col; /* column of the tile */
} Position;

struct AutoUncoverer {
    Position queue[MAX_WIDTH * MAX_HEIGHT]; /* positions of the tiles waiting in line */
    int head;                               /* index of the next tile to process */
    int tail;                               /* index where the next tile is added */
};

// Owner: Arthur
AutoUncoverer *auto_uncoverer_create(void) {
    AutoUncoverer *uncoverer = malloc(sizeof(AutoUncoverer));

    if (uncoverer == NULL) {
        return NULL;
    }

    // the line starts empty
    uncoverer->head = 0;
    uncoverer->tail = 0;

    return uncoverer;
}

// Owner: Arthur
void auto_uncoverer_destroy(AutoUncoverer *uncoverer) {
    // nothing to free if there is no uncoverer
    if (uncoverer == NULL) {
        return;
    }

    free(uncoverer);
}

// Owner: Arthur
void auto_uncoverer_run(AutoUncoverer *uncoverer, Board *board, int row, int col) {
    // empty the line and put the starting tile in it
    uncoverer->head = 0;
    uncoverer->tail = 0;
    uncoverer->queue[uncoverer->tail].row = row;
    uncoverer->queue[uncoverer->tail].col = col;
    uncoverer->tail++;

    // a tile only joins the line once (when it is uncovered),
    // so the line never holds more than MAX_WIDTH * MAX_HEIGHT positions

    // keep going while there are tiles waiting in the line
    while (uncoverer->head < uncoverer->tail) {
        // take the next tile out of the line
        Position current = uncoverer->queue[uncoverer->head];
        uncoverer->head++;

        // look at the 8 neighbours of this tile
        for (int r = current.row - 1; r <= current.row + 1; r++) {
            for (int c = current.col - 1; c <= current.col + 1; c++) {
                Tile *tile = board_tile(board, r, c);

                // NULL means the position is outside the board
                if (tile == NULL) {
                    continue;
                }

                // the current tile has 0 mines around it, so its neighbours are safe.
                // tile_reveal returns 0 for flagged or already uncovered tiles: they are skipped
                if (tile_reveal(tile) == 1 && tile_adjacent_mines(tile) == 0) {
                    // another 0: add it to the line, so its neighbours open too
                    uncoverer->queue[uncoverer->tail].row = r;
                    uncoverer->queue[uncoverer->tail].col = c;
                    uncoverer->tail++;
                }
            }
        }
    }
}
