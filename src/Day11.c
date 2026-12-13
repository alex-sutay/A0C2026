#include <stdbool.h>
#include <string.h>

#include "utils.h"


typedef struct {
    bigint operand;
    bool add_to; // since there's only two instruction types, represent with a bool
    bool has_if;
    bool greater_than;
    bigint if_operand;
} instruction_t;


#define MAX_INSTRUCTIONS 256
instruction_t g_instructions[MAX_INSTRUCTIONS] = { 0 };


int compile(char* input, int* num_ins, bool debug) {
    int i = 0;
    char* if_ptr = NULL;
    char* next_line = NULL;
    char* line = strtok_s(input, "\n", &next_line);

    memset(g_instructions, 0, sizeof(g_instructions));

    while (line) {
        if (line[10] == '+') {
            g_instructions[i].add_to = true;
            g_instructions[i].operand = atof(line + 12);
        } else {
            g_instructions[i].operand = atof(line +6);
        }

        if_ptr = strstr(line, "if");
        if (if_ptr) {
            g_instructions[i].has_if = true;
            g_instructions[i].greater_than = if_ptr[7] == '>';
            g_instructions[i].if_operand = atof(if_ptr + 9);
        }

        PRINT("added instruction %s op %f, has if %d, %c %f\n", g_instructions[i].add_to ? "add to" : "sub from", 
              g_instructions[i].operand, g_instructions[i].has_if, g_instructions[i].greater_than ? '>' : '<', g_instructions[i].if_operand);

        i++;
        line = strtok_s(NULL, "\n", &next_line);
    }
    *num_ins = i;
    return SUCCESS;
}

int day11(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    int num_ins = 0;
    bigint acc = 2026;
    int pc = 0;

    TRY(compile(input, &num_ins, debug));

    for (pc = 0; pc < num_ins; pc++) {
        if (g_instructions[pc].has_if && (
                (g_instructions[pc].greater_than && acc <= g_instructions[pc].if_operand) ||
                (!g_instructions[pc].greater_than && acc >= g_instructions[pc].if_operand))) {
            PRINT("skipping...\n");
            continue;
        }
        if (g_instructions[pc].add_to) {
            PRINT("Adding %f to %f giving ", g_instructions[pc].operand, acc);
            acc += g_instructions[pc].operand;
            PRINT("%f\n", acc);
        } else {
            PRINT("Subtracting %f from %f giving ", acc, g_instructions[pc].operand);
            acc = g_instructions[pc].operand - acc;
            PRINT("%f\n", acc);
        }
    }

    TRY(bigint_to_string(acc, ret_ptr));

    ret = SUCCESS;
cleanup:
    return ret;
}

// ugh there are too many possibilities, my naive "loop the set to check if it's in there" approach won't work
// I'll need a proper set
typedef struct {
    bigint* values;
    bool* filled;
    bigint size;
} bigint_set_t;

#define DEFAULT_SET_SIZE 64

void destroy_set(bigint_set_t* set) {
    FREE(set->values);
    FREE(set->filled);
    FREE(set);
}

int add_to_set(bigint_set_t** set, bigint new_item) {
    int ret = FAILURE;
    bigint_set_t* curr_set = *set;
    bigint idx = 0;

    if (!curr_set) {
        curr_set = CALLOC(sizeof(bigint_set_t));
        if (!curr_set) {
            THROW("calloc failure");
        }
        curr_set->size = DEFAULT_SET_SIZE;
        curr_set->values = calloc(DEFAULT_SET_SIZE, sizeof(bigint));
        curr_set->filled = calloc(DEFAULT_SET_SIZE, sizeof(bool));
    }

    idx = new_item % curr_set->size;

    // TODO add to set, checking if taken

    ret = SUCCESS;
cleanup:
    *set = curr_set;
    return ret;
}

int day11_part2(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    int num_ins = 0;
    int pc = 0;
    bigint_set_t* acc_poss = NULL;
    bigint_set_t* new_poss = NULL;
    int num_new_poss = 0;
    int count = 1;
    bigint check = 0;

    TRY(compile(input, &num_ins, debug));

    TRY(add_to_set(&acc_poss, &count, 2026));

    // Just work backwards. Start at the end, add a new possibility every conditional
    for (pc = num_ins - 1; pc >= 0; pc--) {
        printf("On instruction %d with %d possibilities", pc, count);
        PRINT(", current possibilities: ");
        // check / update every possibility
        for (int i = 0; i < count; i++) {
            PRINT(i == 0 ? "%f" : ", %f", acc_poss[i]);
            
            // apply the inverse
            if (g_instructions[pc].add_to) {
                // this instruction would add to, so the possible previous would be minus that
                //check = acc_poss[i] - g_instructions[pc].operand;
            } else {
                // this instruction would sub from, so the possible previous would be a different sub from
                //check = g_instructions[pc].operand - acc_poss[i];
            }

            if (g_instructions[pc].has_if) {
                // if our current value would skip the if, add it as a new possible
                //if ((g_instructions[pc].greater_than && acc_poss[i] <= g_instructions[pc].if_operand) ||
                //        (!g_instructions[pc].greater_than && acc_poss[i] >= g_instructions[pc].if_operand)) {
                //    TRY(add_to_set(&new_poss, &num_new_poss, acc_poss[i]));
                //}

                // also, if the result would hit the conditional in the instruction, add that one too
                if ((g_instructions[pc].greater_than && check > g_instructions[pc].if_operand) ||
                        (!g_instructions[pc].greater_than && check < g_instructions[pc].if_operand)) {
                    TRY(add_to_set(&new_poss, &num_new_poss, check));
                }
            } else {
                // if there's no conditional, then just add the new value
                TRY(add_to_set(&new_poss, &num_new_poss, check));
            }
        }
        printf("\n");
        // now we have the updated values
        FREE(acc_poss);
        acc_poss = new_poss;
        count = num_new_poss;
        new_poss = NULL;
        num_new_poss = 0;
    }
    PRINT("Current possibilities: %f", acc_poss[0]);
    for (int i = 1; i < count; i++) {
        PRINT(", %f", acc_poss[i])
    }
    PRINT("\n");

    if (count > 0) {
        TRY(int_to_string(count, ret_ptr));
        ret = SUCCESS;
    }
cleanup:
    return ret;
}
