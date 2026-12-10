#include <stdbool.h>
#include <stdio.h>

#include "utils.h"

typedef struct {
    char* raw_data;
    int row_size;
    int num_rows;
} grid_t;

int make_grid(char* input, grid_t** ret_grid, bool debug) {
    int ret = FAILURE;
    grid_t* grid = NULL;
    char* reader = NULL;

    grid = CALLOC(sizeof(grid_t));
    grid->raw_data = input;


    // count the number of items in the row
    for (reader = input; *reader != '\n' && *reader != '\0'; reader++) {
        grid->row_size++;
    }
    if (*reader == '\0') {
        THROW("Didn't find a newline");
    }
    PRINT("Found %d items per row\n", grid->row_size);

    // count the number of rows
    grid->num_rows = 1;
    for (; *reader != '\0'; reader++) {
        if (*reader == '\n') {
            grid->num_rows++;
        }
    }
    PRINT("Found %d rows\n", grid->num_rows);

    ret = SUCCESS;
    *ret_grid = grid;
    grid = NULL;
cleanup:
    FREE(grid);
    return ret;
}

void destroy_grid(grid_t* grid) {
    FREE(grid);
}

int read_from_grid(grid_t* grid, int x, int y, char* ret_c) {
    // x is across, y is down, (0,0) is top left
    int ret = FAILURE;
    if (x >= grid->row_size || x < 0) {
        THROW("Invalid x value");
    }
    if (y >= grid->num_rows || y < 0) {
        THROW("Invalid y value");
    }

    *ret_c = grid->raw_data[(y * (grid->row_size + 1)) + x];

    ret = SUCCESS;
cleanup:
    return ret;
}

int day3(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    grid_t* grid = NULL;
    char c = '\0';
    char other_c[2] = { '\0' };
    int tree_ct = 0;

    TRY(make_grid(input, &grid, debug));

    // maybe this would be more efficient if the grid found the trees while finding the dimensions?
    for (int y = 0; y < grid->num_rows; y++) {
        for (int x = 0; x < grid->row_size; x++) {
            // check for a tree
            TRY(read_from_grid(grid, x, y, &c));
            if (c == '#') {
                // move diagonally down and to the right to find another square corner
                for (int d = 1; d + x < grid->row_size && d + y < grid->num_rows; d++) {
                    TRY(read_from_grid(grid, x+d, y+d, &other_c[0]));
                    if (other_c[0] == '#') {
                        // that's two corners, check the other two
                        TRY(read_from_grid(grid, x, y+d, &other_c[0]));
                        TRY(read_from_grid(grid, x+d, y, &other_c[1]));
                        if (other_c[0] == '#' && other_c[1] == '#') {
                            tree_ct++;
                        }
                    }
                }
            }
        }
    }

    TRY(int_to_string(tree_ct, ret_ptr));
    ret = SUCCESS;
cleanup:
    FREE(grid);
    return ret;
}

int day3_part2(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    grid_t* grid = NULL;
    char c = '\0';
    char other_c[2] = { '\0' };
    int tree_ct = 0;

    TRY(make_grid(input, &grid, debug));

    // maybe this would be more efficient if the grid found the trees while finding the dimensions?
    for (int y = 0; y < grid->num_rows; y++) {
        for (int x = 0; x < grid->row_size; x++) {
            // check for a tree
            TRY(read_from_grid(grid, x, y, &c));
            if (c == '#') {
                // move down and to the right to find another square corner. 
                // This time exploring a lot more, drawing an edge instead of diagonal
                for (int dx = 0; dx + x < grid->row_size; dx++) {
                    for (int dy = 1; dy + y < grid->num_rows; dy++) {
                        TRY(read_from_grid(grid, x+dx, y+dy, &other_c[0]));
                        if (other_c[0] == '#') {
                            // that's two corners, check the other two
                            // far corner
                            if (SUCCESS != read_from_grid(grid, x+dx-dy, y+dy+dx, &other_c[0])) {
                                continue; // the TRY() macro will goto cleanup on failure, we just want to skip this check
                            }
                            // invert for close corner
                            if (SUCCESS != read_from_grid(grid, x-dy, y+dx, &other_c[1])){
                                continue; // the TRY() macro will goto cleanup on failure, we just want to skip this check
                            };
                            if (other_c[0] == '#' && other_c[1] == '#') {
                                tree_ct++;
                            }
                        }
                    }
                }
            }
        }
    }

    TRY(int_to_string(tree_ct, ret_ptr));
    ret = SUCCESS;
cleanup:
    FREE(grid);
    return ret;
}
