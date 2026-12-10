#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "utils.h"


typedef int (*cmp_fun_t)(int, int);


int greater_than(int a, int b) {
    return a > b;
}

int less_than(int a, int b) {
    return (!b) || (a && a < b);  // workaround for 0s
}

int day1_general(char* input, char** ret_ptr, bool debug, cmp_fun_t cmp_fun) {
    int ret = FAILURE;
    char* next_token = NULL;
    char* tok = strtok_s(input, "\n", &next_token);
    int idx = 0;
    int cur_max = 0;
    int cur_max_idx = 0;
    char counts[1000] = {0};
    int maxes[3] = {0};

    // count how many of each number we have
    while (tok) {
        idx = atoi(tok);
        if (idx == 0) {
            PRINT("\"%s\"\n", tok);
        }
        counts[idx]++;
        tok = strtok_s(NULL, "\n", &next_token);
    }

    for (int i = 0; i < 3; i++) {
        // reset
        cur_max = 0;
        cur_max_idx = 0;

        // find the max in the array
        for (idx = 0; idx < sizeof(counts); idx++) {
            if (cmp_fun(counts[idx], cur_max)) {
                cur_max = counts[idx];
                cur_max_idx = idx;
            }
        }
        
        // save the result, 
        maxes[i] = cur_max_idx;
        // and set that one to 0 so we don't pick it again
        counts[cur_max_idx] = 0;
    }

    TRY(int_to_string(maxes[0] * maxes[1] * maxes[2], ret_ptr));

    PRINT("found values %d %d %d, for result %d\n", maxes[0], maxes[1], maxes[2], maxes[0] * maxes[1] * maxes[2]);

    ret = SUCCESS;
cleanup:
    return ret;
}

int day1(char* input, char** ret_ptr, bool debug) {
    return day1_general(input, ret_ptr, debug, greater_than);
}

int day1_part2(char* input, char** ret_ptr, bool debug) {
    return day1_general(input, ret_ptr, debug, less_than);
}
