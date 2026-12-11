#include <stdbool.h>

#include "utils.h"


// used to index into 4 element arrays that represent one value per direction
typedef enum {
    UP,
    RIGHT,
    DOWN,
    LEFT
} directions;

int apply_trace(grid_t* grid, int x, int y, bool dirs[4]) {
    int ret = FAILURE;
    char new = '\0';

    if (dirs[UP]) {
        if (dirs[RIGHT]) {
            new = 'L';
        } else if (dirs[DOWN]) {
            new = '|';
        } else if (dirs[LEFT]) {
            new = 'J';
        }
    } else if (dirs[RIGHT]) {
        if (dirs[DOWN]) {
            new = 'F';
        } else if (dirs[LEFT]) {
            new = '-';
        }
    } else if (dirs[DOWN]) {
        if (dirs[LEFT]) {
            new = '7';
        }
    }

    if (new == '\0') {
        THROW("Not valid dirs");
    }

    TRY(set_in_grid(grid, x, y, new));
    ret = SUCCESS;
cleanup:
    return ret;
}

int check_for_deduction(grid_t* grid, int x, int y) {
    int ret = FAILURE;
    char c = '\0';
    char other_c = '\0';
    bool avail[4] = { false };
    char avail_ct = 0;
    bool must[4] = { false };
    char must_ct = 0;
    bool changed = false;

    TRY(read_from_grid(grid, x, y, &c));

    // if it isn't a broken circuit, we're done here
    if (c != '.') {
        ret = SUCCESS;
        goto cleanup;
    }

    // look up
    if (SUCCESS == read_from_grid(grid, x, y-1, &other_c)) {
        switch (other_c) {
            case '7':
            case '|':
            case 'F':
                must[UP] = true;
                must_ct++;
            case '.':
                avail[UP] = true;
                avail_ct++;
        }
    }
    // look right
    if (SUCCESS == read_from_grid(grid, x+1, y, &other_c)) {
        switch (other_c) {
            case '7':
            case '-':
            case 'J':
                must[RIGHT] = true;
                must_ct++;
            case '.':
                avail[RIGHT] = true;
                avail_ct++;
        }
    }
    // look down
    if (SUCCESS == read_from_grid(grid, x, y+1, &other_c)) {
        switch (other_c) {
            case 'L':
            case '|':
            case 'J':
                must[DOWN] = true;
                must_ct++;
            case '.':
                avail[DOWN] = true;
                avail_ct++;
        }
    }
    // look left
    if (SUCCESS == read_from_grid(grid, x-1, y, &other_c)) {
        switch (other_c) {
            case 'L':
            case 'F':
            case '-':
                must[LEFT] = true;
                must_ct++;
            case '.':
                avail[LEFT] = true;
                avail_ct++;
        }
    }

    if (must_ct > 2 || avail_ct < 2) {
        THROW("Seemingly impossible board?");
    } else if (must_ct == 2) {
        TRY(apply_trace(grid, x, y, must));
        changed = true;
    } else if (avail_ct == 2) {
        TRY(apply_trace(grid, x, y, avail));
        changed = true;
    }

    if (changed) {
        // recurse to check around
        if (y > 0) {
            TRY(check_for_deduction(grid, x, y-1));
        }
        if (x > 0) {
            TRY(check_for_deduction(grid, x-1, y));
        }
        if (y < grid->num_rows - 1) {
            TRY(check_for_deduction(grid, x, y+1));
        }
        if (x < grid->row_size - 1) {
            TRY(check_for_deduction(grid, x+1, y));
        }
    }

    ret = SUCCESS;
cleanup:
    return ret;
}

int day9(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    grid_t* grid = NULL;
    char c = '\0';
    double total = 0;

    TRY(make_grid(input, &grid, debug));

    for (int y = 0; y < grid->num_rows; y++) {
        for (int x = 0; x < grid->row_size; x++) {
            TRY(check_for_deduction(grid, x, y));
        }
    }

    PRINT("New grid:\n%s\n\n", grid->raw_data);

    // it'd be more efficient if I bundled them, but this isn't terrible tbh
    for (int y = 0; y < grid->num_rows; y++) {
        for (int x = 0; x < grid->row_size; x++) {
            TRY(read_from_grid(grid, x, y, &c));
            switch (c) {
                case '|':
                    total += 2 * (1 + y + (1000 * x));
                    break;
                case '-':
                    total += 3 * (1 + y + (1000 * x));
                    break;
                case 'F':
                    total += 5 * (1 + y + (1000 * x));
                    break;
                case '7':
                    total += 7 * (1 + y + (1000 * x));
                    break;
                case 'L':
                    total += 11 * (1 + y + (1000 * x));
                    break;
                case 'J':
                    total += 13 * (1 + y + (1000 * x));
                    break;
            }
        }
    }

    TRY(double_to_string(total, ret_ptr));

    ret = SUCCESS;
cleanup:
    destroy_grid(grid);
    return ret;
}

int day9_part2(char* input, char** ret_ptr, bool debug) {
    return FAILURE;
}
