#include <stdbool.h>
#include <string.h>

#include "utils.h"

// maximum number of instructions
#define MAX_BUFF_SIZE 16

int day4(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    char* this_line = NULL;
    int idx = 0;
    bool good_line = false;
    int needed_ins = 0;
    char ins[MAX_BUFF_SIZE] = { '\0' };
    int total = 0;

    // eat the whole input
    while (*input != '\0') {
        // skip empty lines (and jump the newline each loop)
        if (*input == '\n') {
            input++;
        }
        // while not satisfied
        good_line = false;
        needed_ins = 0;
        this_line = input;
        PRINT("Looking at the line starting '%s'\n", this_line);
        while (!good_line) {
            // increase the number of necessary instructions by 1
            needed_ins++;

            // start with all '?'
            if (needed_ins > MAX_BUFF_SIZE) {
                THROW("somehow needed more instructions than our max line size");
            }
            for (int i = 0; i < needed_ins; i++) {
                ins[i] = '?';
            }

            // iterate the line
            for (idx = 0; ; idx++) {
                // if we hit end of line, we're good
                if (this_line[idx] == '\n' || this_line[idx] == '\0') {
                    good_line = true;
                    PRINT("got a solution with %d instructions, buffer %s\n\n", needed_ins, ins);
                    break;
                }

                // if this char is '?', or if our current instruction set matches it, ignore
                if (this_line[idx] == '?' || this_line[idx] == ins[idx % needed_ins]) {
                    continue;
                }

                // if our current instruction set has '?', put the needed one in
                if (ins[idx % needed_ins] == '?') {
                    ins[idx % needed_ins] = this_line[idx];
                } else {
                    // this instruction set won't work
                    break;
                }
            }
        }

        // now that we've got a good line, increase our total and move the input
        total += needed_ins;
        input += idx;
    }

    TRY(int_to_string(total, ret_ptr));
    ret = SUCCESS;
cleanup:
    return ret;
}

int day4_part2(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    size_t input_len = strlen(input);
    char* clean_input = NULL;
    char* this_c = NULL;
    int idx = 0;
    bool solution = false;
    int needed_ins = 0;
    char* ins = NULL;

    // first try, what if we do the same thing we were doing, but ignore newlines?
    // which firstly since we are using indices, requires a version with the newlines removed
    clean_input = CALLOC(input_len);  // will end up too long but eh fine
    this_c = clean_input;
    while (*input != '\0') {
        if (*input != '\n') {
            *(this_c++) = *input;
        }
        input++;
    }
    PRINT("Trying to find a solution for long line '%s'\n", clean_input);

    while (!solution) {
        // increase the number of necessary instructions by 1
        needed_ins++;

        // start with all '?'
        if (needed_ins > input_len) {
            THROW("somehow needed more instructions than our max line size");
        }
        // except that this time, so we don't have to iterate a whole thing,
        // we're just going to calloc so we get a buffer of all 0s
        FREE(ins);
        ins = CALLOC(needed_ins);

        // iterate the line
        for (idx = 0; ; idx++) {
            PRINT("Checking if %d will work...\n", needed_ins);
            // if we hit end of the string, we're good
            if (clean_input[idx] == '\0') {
                solution = true;
                PRINT("got a solution with %d instructions\n\n", needed_ins);
                break;
            }

            // if this char is '?', or if our current instruction set matches it, ignore
            if (clean_input[idx] == '?' || clean_input[idx] == ins[idx % needed_ins]) {
                continue;
            }

            // if our current instruction set has '\0' (nothing set yet), put the needed one in
            if (ins[idx % needed_ins] == '\0') {
                ins[idx % needed_ins] = clean_input[idx];
            } else {
                // this instruction set won't work
                break;
            }
        }
    }

    TRY(int_to_string(needed_ins, ret_ptr));
    ret = SUCCESS;
cleanup:
    FREE(clean_input);
    FREE(ins);
    return ret;
}
