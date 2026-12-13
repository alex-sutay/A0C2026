#include <stdbool.h>
#include <string.h>
#include <math.h>

#include "utils.h"


#define START_BUFF_SIZE 16

static int parse_input(char* input, char** ret_seed, int* ret_start, int* ret_len) {
    int ret = FAILURE;
    char* seed_start = NULL;
    char* seed = NULL;

    // read the seed
    input += 6;  // skip past "Seed: "
    // I'm just going to shove a null terminator in there tbh
    seed_start = input;
    while (*input != '\n') {
        input++;
    }
    *input = '\0';
    // actually, I want it in an allocated buffer so I can realloc later. Still, this make strcpy easy
    seed = CALLOC(START_BUFF_SIZE);
    TRY(strncpy_s(seed, START_BUFF_SIZE, seed_start, START_BUFF_SIZE));
    *ret_seed = seed;
    seed = NULL;

    // read the start
    input += 17; // skip past "\nPassword start: "
    *ret_start = atoi(input);
    input += ((int)log10(*ret_start)) + 2;  // skip past the number and the newline

    // read the len
    input += 17; // skip past "Password length: "
    *ret_len = atoi(input);

    ret = SUCCESS;
cleanup:
    FREE(seed);
    return ret;
}


int day8(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    char* ret_str = NULL;
    char* seed_str = NULL;
    int pass_start = 0;
    int pass_len = 0;
    size_t cur_len = 0;
    size_t buff_len = START_BUFF_SIZE;

    TRY(parse_input(input, &seed_str, &pass_start, &pass_len));

    PRINT("parsed seed '%s', start %d len %d\n", seed_str, pass_start, pass_len);

    cur_len = strlen(seed_str);

    for (int step = 1; cur_len < pass_start + pass_len; step++) {
        // first, check that this will fit (I don't think it can more than double, but simple loop makes sure we don't break just in case)
        while (cur_len + step >= buff_len) {
            seed_str = realloc(seed_str, buff_len * 2);
            buff_len *= 2;
        }

        // do the step
        for (int idx = (2 * step) - 2; idx >= (step - 1); idx--) {
            seed_str[cur_len++] = seed_str[idx];
        }
        if (debug) {
            // really only matters if we're printing it
            seed_str[cur_len] = '\0';
        }

        PRINT("Step %d, seed string is up to %zd chars (needs %d): %s\n", step, cur_len, pass_len + pass_start, seed_str);
    }

    // grab that pass
    ret_str = CALLOC(pass_len + 1);
    TRY(strncpy_s(ret_str, pass_len + 1, seed_str + pass_start - 1, pass_len));

    *ret_ptr = ret_str;
    ret_str = NULL;
    ret = SUCCESS;
cleanup:
    FREE(ret_str);
    return ret;
}

#define MAX_BLOCKS_PROBABLY 100000000
bigint g_block_bounds[MAX_BLOCKS_PROBABLY] = { 0 };

char get_char_at_idx(char* seed, bigint idx, bool debug) {
    int block = 0;
    int inner_idx = 0;
    bigint match_idx =0;

    // find what block it's in
    for (block = 0; block < MAX_BLOCKS_PROBABLY; block++) {
        if (idx <= g_block_bounds[block]) {
            break;
        }
    }

    if (block == 0) {
        // it's in the string
        PRINT("idx %lld is in the str: %c", idx, seed[(int)idx-1]);
        return seed[(int)idx-1];
    }

    // calc index within the block (if there's only 1,000 or so blocks, inner idx is capped at each block size, this will be an int)
    inner_idx = (int)(g_block_bounds[block] - idx);

    // calc the index of the matching char
    match_idx = block + inner_idx;

    PRINT("looking at idx %lld, it's in block %d, %d in the block, so it matched %lld\n", 
          idx, block, inner_idx, match_idx);

    // return that one
    return get_char_at_idx(seed, match_idx, debug);
}

int day8_part2(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    char* seed_str = NULL;
    int _pass_start = 0;
    bigint pass_start = 0;
    int pass_len = 0;
    bigint block_boundary = 0;
    char* ret_str = NULL;

    TRY(parse_input(input, &seed_str, &_pass_start, &pass_len));

    pass_start = ((bigint)_pass_start) + 100000000000000ll;
 
    // populate the block bounds we need
    block_boundary = (bigint)strlen(seed_str);
    g_block_bounds[0] = block_boundary;
    for (int i = 1; block_boundary < pass_start + pass_len; i++) {
        if (i >= MAX_BLOCKS_PROBABLY) {
            THROW("need more blocks");
        }
        block_boundary += i;
        g_block_bounds[i] = block_boundary;
        PRINT("Added %lld block boundary\n", block_boundary);
    }

    // get the chars
    ret_str = CALLOC(pass_len + 1);
    for (int i = 0; i < pass_len; i++) {
        ret_str[i] = get_char_at_idx(seed_str, pass_start + i, debug);
    }

    *ret_ptr = ret_str;
    ret_str = NULL;
    ret = SUCCESS;
cleanup:
    FREE(ret_str);
    return ret;
}
