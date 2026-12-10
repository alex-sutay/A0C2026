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


typedef enum {
    AT,
    AWAY_FROM,
    BETWEEN,
    LINE  // when it's part of a between, but not the middle part
} clue_t;

typedef struct {
    clue_t clue;
    int x;
    int y;
    char* ref1;
    char* ref2;
    bool checking;  // new for part 2, this means we're already checking it as part of the recursion, so we don't loop
    void* next; // also new in part 2, these guys are sort of linked lists now. I'm not happy about it
} location_t;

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
        if (!strcmp(key, g_hmap_array[key_hash].key)) {
            // matching key, overwrite...  (no longer generic, whoops)
            FREE(((location_t*)g_hmap_array[key_hash].item)->ref1);
            FREE(((location_t*)g_hmap_array[key_hash].item)->ref2);
            FREE(g_hmap_array[key_hash].item);
            break;
        }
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

bool in_map(char* key) {
    int key_hash = hash(key) % MAP_SIZE;
    int key_hash_save = key_hash;

    while (g_hmap_array[key_hash].key) {
        if (!strcmp(key, g_hmap_array[key_hash].key)) {
            // matching key, it's in there
            return true;
        }
        key_hash = (key_hash + 1) % MAP_SIZE;
        if (key_hash == key_hash_save) {
            // full hashmap? In any case we looped the whole thing and it's not in there
            break;
        }
    }
    
    return false;
}

// tbh I don't think we need to remove from map.


int append_in_map(char* key, location_t* item) {
    int ret = FAILURE;
    location_t* parent = NULL;

    if (SUCCESS != get_from_map(key, &parent)) {
        // not in map yet
        TRY(add_to_map(key, item));
    } else {
        // walk to end of link chain
        while (parent->next) {
            parent = parent->next;
        }
        parent->next = item;
    }

    ret = SUCCESS;
cleanup:
    return ret;
}


int build_map(char* input, bool debug) {
    int ret = FAILURE;
    location_t* this_loc = NULL;
    char* this_key = NULL;
    size_t key_len = 0;
    char* refs[2] = { 0 };
    location_t* extra_loc = NULL;
    char* extra_ref = NULL;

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
                refs[0] = CALLOC(MAX_STR_LEN);
                this_loc->ref1 = refs[0];
                if (1 != sscanf_s(input, "%s", this_loc->ref1, MAX_STR_LEN)) {
                    THROW("sscanf failure");
                }
                input += strlen(this_loc->ref1) + 5; // skip past " and "
                refs[1] = CALLOC(MAX_STR_LEN);
                this_loc->ref2 = refs[1];
                if (1 != sscanf_s(input, "%s", this_loc->ref2, MAX_STR_LEN)) {
                    THROW("sscanf failure");
                }
                input += strlen(this_loc->ref2);

                // ALSO! Add the two refs as "line" types
                for (int i = 0; i < 2; i++) {
                    extra_ref = CALLOC(MAX_STR_LEN);
                    strncpy_s(extra_ref, MAX_STR_LEN, refs[i], MAX_STR_LEN);
                    extra_loc = CALLOC(sizeof(location_t));
                    extra_loc->clue = LINE;
                    extra_loc->ref1 = CALLOC(MAX_STR_LEN)
                    strncpy_s(extra_loc->ref1, MAX_STR_LEN, refs[!i], MAX_STR_LEN);  // [!i] works since it's only a loop of 2
                    extra_loc->ref2 = CALLOC(MAX_STR_LEN);
                    strncpy_s(extra_loc->ref2, MAX_STR_LEN, this_key, MAX_STR_LEN);
                    PRINT("Created clue for %s with type %d, coord (%d,%d), refs '%s', '%s'\n", 
                        extra_ref, extra_loc->clue, extra_loc->x, extra_loc->y, extra_loc->ref1, extra_loc->ref2);
                    TRY(append_in_map(extra_ref, extra_loc));
                }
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

                // ALSO! This implies the ref is just as far away in the opposite direction
                extra_ref = CALLOC(MAX_STR_LEN);
                strncpy_s(extra_ref, MAX_STR_LEN, this_loc->ref1, MAX_STR_LEN);
                extra_loc = CALLOC(sizeof(location_t));
                extra_loc->clue = AWAY_FROM;
                extra_loc->x = -this_loc->x;
                extra_loc->y = -this_loc->y;
                extra_loc->ref1 = CALLOC(MAX_STR_LEN)
                strncpy_s(extra_loc->ref1, MAX_STR_LEN, this_key, MAX_STR_LEN);
                PRINT("Created clue for %s with type %d, coord (%d,%d), refs '%s', '%s'\n", 
                    extra_ref, extra_loc->clue, extra_loc->x, extra_loc->y, extra_loc->ref1, extra_loc->ref2);
                TRY(append_in_map(extra_ref, extra_loc));
        }
        PRINT("Created clue for %s with type %d, coord (%d,%d), refs '%s', '%s'\n", 
              this_key, this_loc->clue, this_loc->x, this_loc->y, this_loc->ref1, this_loc->ref2);
        TRY(append_in_map(this_key, this_loc));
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
    bool found = false;

    TRY(get_from_map(key, &this_loc));

    /////  CURRENT THEORY : Order matters. We're locking in a bad order, so later checks are locked out and exhausting their options
    // when really they could work if we weren't searching this way.
    // hm. So, that makes it complicated.

    if (this_loc->checking == true) {
        // already checking this location, don't loop
        THROW("already checking for %s, not looping", key);
    }

    this_loc->checking = true;

    while (!found) {
        PRINT("Next clue for %s, it's type %d, coord (%d,%d), refs '%s', '%s'\n", 
            key, this_loc->clue, this_loc->x, this_loc->y, this_loc->ref1, this_loc->ref2);
        switch (this_loc->clue) {
            case AT:
                *ret_x = this_loc->x;
                *ret_y = this_loc->y;
                found = true;
                break;
            case AWAY_FROM:
                if (SUCCESS != get_coords(this_loc->ref1, &tmp_x, &tmp_y, debug)) {
                    break;
                }
                *ret_x = this_loc->x + tmp_x;
                *ret_y = this_loc->y + tmp_y;
                found = true;
                break;
            case BETWEEN:
                if (SUCCESS != get_coords(this_loc->ref1, &tmp_x, &tmp_y, debug)) {
                    break;
                }
                if (SUCCESS != get_coords(this_loc->ref2, &tmp_x_2, &tmp_y_2, debug)) {
                    break;
                }
                *ret_x = (tmp_x + tmp_x_2) / 2;
                *ret_y = (tmp_y + tmp_y_2) / 2;
                found = true;
                break;
            case LINE:
                // ref 2 is the middle
                if (SUCCESS != get_coords(this_loc->ref1, &tmp_x, &tmp_y, debug)) {
                    break;
                }
                if (SUCCESS != get_coords(this_loc->ref2, &tmp_x_2, &tmp_y_2, debug)) {
                    break;
                }
                *ret_x = tmp_x_2 + (tmp_x_2 - tmp_x);
                *ret_y = tmp_y_2 + (tmp_y_2 - tmp_y);
                found = true;
                break;
            default:
                THROW("Got unknown clue type %d", this_loc->clue);
        }
        if (!found) {
            this_loc = this_loc->next;
            if (!this_loc) {
                THROW("trying to key %s ran out of options", key);
            }
        }
    }

    PRINT("Found the coords of %s to be (%d,%d)\n", key, *ret_x, *ret_y);

    this_loc->checking = false;
    ret = SUCCESS;
cleanup:
    return ret;
}


int day7(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    int x = 0;
    int y = 0;
    char* ret_str = NULL;

    // build the map from the input
    TRY(build_map(input, debug));

    // get the shovel
    TRY(get_coords("SHOVEL", &x, &y, debug));
    
    ret_str = CALLOC(32); // I'm not going to bother counting for efficiency
    if (-1 == snprintf(ret_str, 32, "(%d,%d)", x, y)) {
        THROW("snprintf failure");
    }
    *ret_ptr = ret_str;

    ret = SUCCESS;
cleanup:
    destroy_map();
    return ret;
}

int day7_part2(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    int x = 0;
    int y = 0;
    char* ret_str = NULL;
    // Ah they got me. So 'X' is part of a between clue, not explicitly stated where it is.
    // No matter, I will make the map builder more complex. In this build, betweens get an extra type
    
    // ok so that doesn't fully solve the problem. It's not the only one that's backwards.
    // I think we also need to do the offsets backwards.
    // so, we're probably going to need multiple entries in the hashmap.
    // which means it's tragically linked list time.
    // so that is unfortunate. I'm going to leave the memory leaking for now because ughhhhh
    // also I'll need a way while recursing to indicate that we are in a loop and go back up.

    // build the map from the input
    TRY(build_map(input, debug));

    PRINT("\n\n ~~ MAP BUILT, BEGINNING THE SEARCH ~~ \n\n")

    TRY(get_coords("X", &x, &y, debug));
    
    ret_str = CALLOC(32); // I'm not going to bother counting for efficiency
    if (-1 == snprintf(ret_str, 32, "(%d,%d)", x, y)) {
        THROW("snprintf failure");
    }
    *ret_ptr = ret_str;

    ret = SUCCESS;
cleanup:
    destroy_map();
    return ret;
}