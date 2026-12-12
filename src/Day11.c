#include <stdbool.h>
#include <string.h>

#include "utils.h"


typedef struct {
    double operand;
    bool add_to; // since there's only two instruction types, represent with a bool
    bool has_if;
    bool greater_than;
    bool real;
    double if_operand;
} instruction_t;


#define MAX_INSTRUCTIONS 256
instruction_t g_instructions[MAX_INSTRUCTIONS] = { 0 };


int compile(char* input, bool debug) {
    int i = 0;
    char* if_ptr = NULL;
    char* next_line = NULL;
    char* line = strtok_s(input, "\n", &next_line);

    memset(g_instructions, 0, sizeof(g_instructions));

    while (line) {
        g_instructions[i].real = true;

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
    return SUCCESS;
}

int day11(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    double acc = 2026;
    int pc = 0;

    TRY(compile(input, debug));

    while (g_instructions[pc].real) {
        if (g_instructions[pc].has_if && (
                (g_instructions[pc].greater_than && acc <= g_instructions[pc].if_operand) ||
                (!g_instructions[pc].greater_than && acc >= g_instructions[pc].if_operand))) {
            PRINT("skipping...\n");
            pc++;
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
        pc++;
    }

    TRY(double_to_string(acc, ret_ptr));

    ret = SUCCESS;
cleanup:
    return ret;
}

int day11_part2(char* input, char** ret_ptr, bool debug) {
    return FAILURE;
}
