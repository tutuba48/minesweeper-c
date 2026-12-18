#include <stdlib.h>
#include "tile.h"

struct Tile {
    int has_mine;       /* 1 if this tile has a mine, 0 if not */
    int is_revealed;    /* 1 if the tile is uncovered, 0 if not */
    int is_flagged;     /* 1 if the tile has a flag, 0 if not */
    int adjacent_mines; /* number of mines around the tile (0-8) */
};

// Owner: Arthur
Tile *tile_create(void) {
    Tile *tile = malloc(sizeof(Tile));

    // malloc returns NULL when there is no free memory
    if (tile == NULL) {
        return NULL;
    }

    // a new tile starts covered, without a mine and without a flag
    tile_reset(tile);

    return tile;
}

// Owner: Arthur
void tile_destroy(Tile *tile) {
    // nothing to free if there is no tile
    if (tile == NULL) {
        return;
    }

    free(tile);
}

// Owner: Arthur
void tile_reset(Tile *tile) {
    tile->has_mine = 0;
    tile->is_revealed = 0;
    tile->is_flagged = 0;
    tile->adjacent_mines = 0;
}

// Owner: Arthur
void tile_place_mine(Tile *tile) {
    tile->has_mine = 1;
}

// Owner: Arthur
int tile_has_mine(const Tile *tile) {
    return tile->has_mine;
}

// Owner: Arthur
void tile_set_adjacent_mines(Tile *tile, int count) {
    tile->adjacent_mines = count;
}

// Owner: Arthur
int tile_adjacent_mines(const Tile *tile) {
    return tile->adjacent_mines;
}

// Owner: Arthur
int tile_reveal(Tile *tile) {
    // a flag protects the tile, and an uncovered tile cannot be uncovered again
    if (tile->is_flagged || tile->is_revealed) {
        return 0;
    }

    tile->is_revealed = 1;
    return 1;
}

// Owner: Arthur
int tile_is_revealed(const Tile *tile) {
    return tile->is_revealed;
}

// Owner: Arthur
int tile_toggle_flag(Tile *tile) {
    // an uncovered tile cannot get a flag
    if (tile->is_revealed) {
        return 0;
    }

    // no flag -> put one, flag -> remove it
    if (tile->is_flagged) {
        tile->is_flagged = 0;
    } else {
        tile->is_flagged = 1;
    }

    return 1;
}

// Owner: Arthur
int tile_is_flagged(const Tile *tile) {
    return tile->is_flagged;
}
