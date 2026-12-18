#ifndef TILE_H
#define TILE_H

typedef struct Tile Tile;

/* Creates a covered tile without a mine. Returns NULL if there is no memory. Owner: Arthur */
Tile *tile_create(void);

/* Frees the tile. Does nothing if tile is NULL. Owner: Arthur */
void tile_destroy(Tile *tile);

/* Makes the tile covered again, without a mine and without a flag. Owner: Arthur */
void tile_reset(Tile *tile);

/* Puts a mine on the tile. Owner: Arthur */
void tile_place_mine(Tile *tile);

/* Returns 1 if the tile has a mine, 0 if not. Owner: Arthur */
int tile_has_mine(const Tile *tile);

/* Saves how many mines are around the tile (0-8). Owner: Arthur */
void tile_set_adjacent_mines(Tile *tile, int count);

/* Returns how many mines are around the tile (0-8). Owner: Arthur */
int tile_adjacent_mines(const Tile *tile);

/* Uncovers the tile. Returns 1 if it worked,
   0 if the tile has a flag or is already uncovered. Owner: Arthur */
int tile_reveal(Tile *tile);

/* Returns 1 if the tile is uncovered, 0 if not. Owner: Arthur */
int tile_is_revealed(const Tile *tile);

/* Puts a flag, or removes it if there is one. Returns 1 if it worked,
   0 if the tile is already uncovered. Owner: Arthur */
int tile_toggle_flag(Tile *tile);

/* Returns 1 if the tile has a flag, 0 if not. Owner: Arthur */
int tile_is_flagged(const Tile *tile);

#endif
