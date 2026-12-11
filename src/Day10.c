#include <stdbool.h>

#include "utils.h"


int count_steps_rec(grid_t* grid, int x, int y, int prev_x, int prev_y, int steps, bool debug) {
    int ret = FAILURE;
    char c = '0';

    for (int x_diff = -1; x_diff < 2; x_diff+=2) {
        // it's all corridors, so no loops, so we just have to not go backwards
        if (x+x_diff != prev_x && SUCCESS == read_from_grid(grid, x+x_diff, y, &c)) {
            if (c == 'S') {
                return steps + 1;
            } else if (c == '.') {
                ret = count_steps_rec(grid, x+x_diff, y, x, y, steps+1, debug);
                if (ret != FAILURE) {
                    return ret;
                }
            }
        }
    }
    for (int y_diff = -1; y_diff < 2; y_diff+=2) {
        // it's all corridors, so no loops, so we just have to not go backwards
        if (y+y_diff != prev_y && SUCCESS == read_from_grid(grid, x, y+y_diff, &c)) {
            if (c == 'S') {
                return steps + 1;
            } else if (c == '.') {
                ret = count_steps_rec(grid, x, y+y_diff, x, y, steps+1, debug);
                if (ret != FAILURE) {
                    return ret;
                }
            }
        }
    }

    // no valid path forward
    return FAILURE;
}

int count_steps(grid_t* grid, int x, int y, int* ret_count, bool debug) {
    int steps = count_steps_rec(grid, x, y, -1, -1, 0, debug);
    if (steps == FAILURE) {
        return FAILURE;
    } else {
        *ret_count = steps;
        return SUCCESS;
    }
}

int day10(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    double total = 1; // 1 to start because we are going *= for today
    char* next_grid_input = NULL;
    grid_t* this_grid = NULL;
    char c = '\0';
    int this_count = 0;
    int total_count = 0;

    // find the end of the first grid and put a NULL there so we can parse out just one grid
    next_grid_input = input;
    while (next_grid_input) {
        input = next_grid_input;
        while ((next_grid_input[0] != '\n' || next_grid_input[1] != '\n') && next_grid_input[0]) {
            next_grid_input++;
        }
        if (next_grid_input[0]) {
            *next_grid_input = '\0';
            next_grid_input += 2;
        } else {
            next_grid_input = NULL;
        }

        TRY(make_grid(input, &this_grid, debug));
        
        total_count = 0;
        for (int y = 0; y < this_grid->num_rows; y++) {
            for (int x = 0; x < this_grid->row_size; x++) {
                TRY(read_from_grid(this_grid, x, y, &c));
                if (c == '@') {
                    TRY(count_steps(this_grid, x, y, &this_count, debug));
                    total_count += this_count;
                }
            }
        }

        total *= total_count;

        destroy_grid(this_grid);
        this_grid = NULL;
    }

    TRY(double_to_string(total, ret_ptr));

    ret = SUCCESS;
cleanup:
    destroy_grid(this_grid);
    return ret;
}

int day10_part2(char* input, char** ret_ptr, bool debug) {
    return FAILURE;
}
