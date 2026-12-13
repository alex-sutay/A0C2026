#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "utils.h"

#define BUFF_ALLOC_UNIT 1024

int read_file(char* path, char** ret_ptr) {
    int ret = FAILURE;
    char ch = '\0';
    FILE *fp = NULL;
    int cur_buff_size = BUFF_ALLOC_UNIT;
    char* buff = malloc(cur_buff_size);
    int count = 0;

    fopen_s(&fp, path, "r");

    if (fp == NULL) {
        THROW("Unable to open file.");
    }

    while ((ch = fgetc(fp)) != EOF) {
        if (count >= cur_buff_size) {
            cur_buff_size += BUFF_ALLOC_UNIT;
            buff = realloc(buff, cur_buff_size);
        }
        buff[count++] = ch;
    }

    buff[count] = '\0';

    ret = SUCCESS;
    *ret_ptr = buff;
    buff = NULL;
cleanup:
    CLOSE(fp);
    FREE(buff);
    return ret;
}

int read_input_no_newline(char* input, int input_size) {
    int ret = FAILURE;
    size_t len = 0;
    
    if (fgets(input, input_size, stdin) == NULL) {
        THROW("fgets() failed");
    }

    len = strlen(input);
    if (len > 0) {
        if (input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
    } else {
        THROW("got no input");
    }

    ret = SUCCESS;
cleanup:
    return ret;
}

int read_input_until_empty_line(char* input, int input_size) {
    int ret = FAILURE;
    int offset = 0;

    while (true) {
        if (fgets(input + offset, input_size - offset, stdin) == NULL) {
            THROW("fgets() failed");
        }

        // if we read just a newline, it's empty line, done
        if (input[offset] == '\n') {
            input[offset-1] = '\0';  // (we don't actually want to include the empty line)
            break;
        }

        offset = (int)strlen(input);
    }

    ret = SUCCESS;
cleanup:
    return ret;
}

int int_to_string(int x, char** ret_ptr) {
    int ret = FAILURE;
    int size = (int)log10(x) + 2;
    char* str = CALLOC(size);

    if (-1 == snprintf(str, size, "%d", x)) {
        THROW("snprintf failure");
    }

    *ret_ptr = str;
    str = NULL;
    ret = SUCCESS;
cleanup:
    FREE(str);
    return ret;
}

int double_to_string(double x, char** ret_ptr) {
    int ret = FAILURE;
    int size = (int)log10(x) + 2;
    char* str = CALLOC(size);

    if (-1 == snprintf(str, size, "%f", x)) {
        THROW("snprintf failure");
    }

    *ret_ptr = str;
    str = NULL;
    ret = SUCCESS;
cleanup:
    FREE(str);
    return ret;
}

int bigint_to_string(bigint x, char** ret_ptr) {
    int ret = FAILURE;
    int size = snprintf(NULL, 0, "%lld", x) + 1;  // cheeky way to find out how many chars it would write without math (log10 wants other data types)
    char* str = CALLOC(size);

    if (-1 == snprintf(str, size, "%lld", x)) {
        THROW("snprintf failure");
    }

    *ret_ptr = str;
    str = NULL;
    ret = SUCCESS;
cleanup:
    FREE(str);
    return ret;
}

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
        THROW("Invalid x value: %d", x);
    }
    if (y >= grid->num_rows || y < 0) {
        THROW("Invalid y value: %d", y);
    }

    *ret_c = grid->raw_data[(y * (grid->row_size + 1)) + x];

    ret = SUCCESS;
cleanup:
    return ret;
}

int set_in_grid(grid_t* grid, int x, int y, char c) {
    // x is across, y is down, (0,0) is top left
    int ret = FAILURE;
    if (x >= grid->row_size || x < 0) {
        THROW("Invalid x value: %d", x);
    }
    if (y >= grid->num_rows || y < 0) {
        THROW("Invalid y value: %d", y);
    }

    grid->raw_data[(y * (grid->row_size + 1)) + x] = c;

    ret = SUCCESS;
cleanup:
    return ret;
}
