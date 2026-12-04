#include <stdbool.h>

#include "utils.h"

// maximum number of instructions
#define MAX_BUFF_SIZE 16

int day4(char* input, int* ret_ptr, bool debug) {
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

    *ret_ptr = total;
    ret = SUCCESS;
cleanup:
    return ret;
}

int day4_part2(char* input, int* ret_ptr, bool debug) {
    int ret = FAILURE;
    *ret_ptr = -1;
    PRINT("Not yet implemented\n");
    return ret;
}
