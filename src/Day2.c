#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "utils.h"


char g_array[] = {'r', 'o', 'y', 'g', 'b', 'v'};


int char_to_idx(char c, int* ret_idx) {
    int ret = FAILURE;
    
    for (int i = 0; i < sizeof(g_array); i++) {
        if (c == g_array[i]) {
            *ret_idx = i;
            ret = SUCCESS;
            break;
        }
    }

    return ret;
}


int day2(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    int at_idx = 0;
    int next_idx = 0;
    size_t steps = strlen(input);
    int total = 0;

    // initial state
    TRY(char_to_idx('r', &at_idx));

    for (int i = 0; i < steps; i++) {
        TRY(char_to_idx(input[i], &next_idx));

        if (at_idx == next_idx) {
            total += sizeof(g_array);
        } else {
            total += (next_idx - at_idx + sizeof(g_array)) % sizeof(g_array);
        }

        at_idx = next_idx;
    }

    PRINT("Took %d steps\n", total);
    TRY(int_to_string(total, ret_ptr));
    ret = SUCCESS;

cleanup:
    return ret;
}

int day2_part2(char* input, char** ret_ptr, bool debug) {
    // I'm pretty sure the longest distance will always be:
    // All of the 'r' available in a row,
    // Move to next furthest input ('v' if available, else 'b', else 'g', etc.)
    // All of those available in a row
    
    // So my strategy will be to pass over the list and count each letter,
    // then calc how far that gets us
    int ret = FAILURE;
    int counts[sizeof(g_array)] = { 0 };
    int this_idx = 0;
    size_t char_count = strlen(input);
    int total = 0;
    int last_idx = 0;

    // count how many of each we have
    for (int i = 0; i < char_count; i++) {
        TRY(char_to_idx(input[i], &this_idx));
        counts[this_idx]++;
    }

    // count how far that gets us
    total = sizeof(g_array) * counts[0];  // starting with a full trip for each 'r'
    for (int i = sizeof(g_array) - 1; i > 0; i--) {
        // sneaky, we gotta check for missing letters (I noticed there's no 'y' in my input)
        if (counts[i]) {
            // step from the last idx to this one
            total += (i - last_idx + sizeof(g_array)) % sizeof(g_array);
            last_idx = i;
            // then each other of this letter is worth a full trip
            total += sizeof(g_array) * (counts[i] - 1);
        }
    }

    PRINT("Maximum of %d steps\n", total);
    TRY(int_to_string(total, ret_ptr));
    ret = SUCCESS;

cleanup:
    return ret;
}