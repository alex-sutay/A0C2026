#include <stdbool.h>
#include <string.h>
#include <math.h>

#include "utils.h"


// goddamn it today I need to make a hashmap
// because the whole point is I'm practicing C
// so I can't just... not.
// welp.

#define MAP_SIZE 4096 // hopefully there aren't more than that cause I don't wanna do dynamic sizing
#define MAX_STR_LEN 16

typedef struct {
    char* key;
    void* item;
} hmap_entry_t;

hmap_entry_t g_hmap_array[MAP_SIZE] = { NULL };

// this is just stolen djb2. I'm not bothering to come up with my own hash function or import a crypto lib
unsigned long hash(unsigned char *str)
{
    unsigned long hash = 5381;
    int c;

    while (c = *str++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash;
}


int get_from_map(char* key, void** item) {
    int ret = FAILURE;
    int key_hash = hash(key) % MAP_SIZE;

    while (g_hmap_array[key_hash].key && strcmp(key, g_hmap_array[key_hash].key)) {
        key_hash = (key_hash + 1) % MAP_SIZE;
    }

    // lookup got null, missed somehow
    if (!g_hmap_array[key_hash].key) {
        THROW("missed key '%s' in get_from_map", key);
    }

    *item = g_hmap_array[key_hash].item;

    ret = SUCCESS;
cleanup:
    return ret;
}


int add_to_map(char* key, void* item) {
    int ret = FAILURE;
    int key_hash = hash(key) % MAP_SIZE;
    int key_hash_save = key_hash;

    while (g_hmap_array[key_hash].key) {
        key_hash = (key_hash + 1) % MAP_SIZE;
        if (key_hash == key_hash_save) {
            THROW("somehow the hashmap is full.");
        }
    }

    g_hmap_array[key_hash].key = key;
    g_hmap_array[key_hash].item = item;

    ret = SUCCESS;
cleanup:
    return ret;
}

// tbh I don't think we need to remove from map.

typedef enum {
    AT,
    AWAY_FROM,
    BETWEEN
} clue_t;

typedef struct {
    clue_t clue;
    int x;
    int y;
    char* ref1;
    char* ref2;
} location_t;


int build_map(char* input, bool debug) {
    int ret = FAILURE;
    location_t* this_loc = NULL;
    char* this_key = NULL;
    size_t key_len = 0;

    while (*input) {
        if (*input == '\n') {
            input++;
            continue;
        }

        this_loc = CALLOC(sizeof(location_t));
        this_key = CALLOC(MAX_STR_LEN);
        if (1 != sscanf_s(input, "%s", this_key, MAX_STR_LEN)) {
            THROW("sscanf failure");
        }
        key_len = strlen(this_key);

        // skip past key and " is "
        input += key_len + 4;
        switch (*input) {
            case 'a':
                this_loc->clue = AT;
                input += 3;  // skip past "at "
                if (2 != sscanf_s(input, "%d,%d", &(this_loc->x), &(this_loc->y))) {
                    THROW("sscanf failure");
                }
                input += ((int)log10(abs(this_loc->x))) + ((int)log10(abs(this_loc->y))) + 3;
                break;
            case 'b':
                this_loc->clue = BETWEEN;
                input += 8; // skip past "between "
                this_loc->ref1 = CALLOC(MAX_STR_LEN);
                if (1 != sscanf_s(input, "%s", this_loc->ref1, MAX_STR_LEN)) {
                    THROW("sscanf failure");
                }
                input += strlen(this_loc->ref1) + 5; // skip past " and "
                this_loc->ref2 = CALLOC(MAX_STR_LEN);
                if (1 != sscanf_s(input, "%s", this_loc->ref2, MAX_STR_LEN)) {
                    THROW("sscanf failure");
                }
                input += strlen(this_loc->ref2);
                break;
            default:
                this_loc->clue = AWAY_FROM;
                if (2 != sscanf_s(input, "%d,%d", &(this_loc->x), &(this_loc->y))) {
                    THROW("sscanf failure");
                }
                // super hacky, but works
                input += (this_loc->x ? ((int)log10(abs(this_loc->x))) : 1) + (this_loc->y ? ((int)log10(abs(this_loc->y))) : 1) + 5;
                input += 6;  // skip past " from "
                this_loc->ref1 = CALLOC(MAX_STR_LEN);
                if (1 != sscanf_s(input, "%s", this_loc->ref1, MAX_STR_LEN)) {
                    THROW("sscanf failure");
                }
                input += strlen(this_loc->ref1);
        }
        PRINT("Created clue for %s with type %d, coord (%d,%d), refs '%s', '%s'\n", 
              this_key, this_loc->clue, this_loc->x, this_loc->y, this_loc->ref1, this_loc->ref2);
        TRY(add_to_map(this_key, this_loc));
    }

    ret = SUCCESS;
cleanup:
    return ret;
}

void destroy_map() {
    location_t* this_loc = NULL;

    for (int i = 0; i < MAP_SIZE; i++) {
        FREE(g_hmap_array[i].key);
        this_loc = g_hmap_array[i].item;
        if (this_loc) {
            FREE(this_loc->ref1);
            FREE(this_loc->ref2);
            FREE(this_loc);
        }
    }
}


int get_coords(char* key, int* ret_x, int* ret_y, bool debug) {
    int ret = FAILURE;
    int tmp_x = 0;
    int tmp_y = 0;
    int tmp_x_2 = 0;
    int tmp_y_2 = 0;
    location_t* this_loc;

    TRY(get_from_map(key, &this_loc));
    PRINT("Looked up clue for %s, it's type %d, coord (%d,%d), refs '%s', '%s'\n", 
          key, this_loc->clue, this_loc->x, this_loc->y, this_loc->ref1, this_loc->ref2);

    // I think the recursion breaks on circular dependancy, but I also think that would mean it's impossible, so eh I leave it
    switch (this_loc->clue) {
        case AT:
            *ret_x = this_loc->x;
            *ret_y = this_loc->y;
            break;
        case AWAY_FROM:
            TRY(get_coords(this_loc->ref1, &tmp_x, &tmp_y, debug));
            *ret_x = this_loc->x + tmp_x;
            *ret_y = this_loc->y + tmp_y;
            break;
        case BETWEEN:
            TRY(get_coords(this_loc->ref1, &tmp_x, &tmp_y, debug));
            TRY(get_coords(this_loc->ref2, &tmp_x_2, &tmp_y_2, debug));
            *ret_x = (tmp_x + tmp_x_2) / 2;
            *ret_y = (tmp_y + tmp_y_2) / 2;
            break;
        default:
            THROW("Got unknown clue type %d", this_loc->clue);
    }

    PRINT("Found the coords of %s to be (%d,%d)\n", key, *ret_x, *ret_y);

    ret = SUCCESS;
cleanup:
    return ret;
}


int day7(char* input, int* ret_ptr, bool debug) {
    int ret = FAILURE;
    int x = 0;
    int y = 0;

    // build the map from the input
    TRY(build_map(input, debug));

    // get the shovel
    TRY(get_coords("SHOVEL", &x, &y, debug));
    
    // temporary until I adjust main to accept a ret string instead of a ret int
    printf("SHOVEL is at (%d, %d)\n", x, y);

    ret = SUCCESS;
cleanup:
    destroy_map();
    return ret;
}

int day7_part2(char* input, int* ret_ptr, bool debug) {
    *ret_ptr = -1;
    PRINT("Not yet implemented");
    return FAILURE;
}