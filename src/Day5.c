#include <stdbool.h>
#include <string.h>

#include "utils.h"

typedef enum {
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    BACKSPACE,
} operation_t;

typedef struct {
    operation_t op;
    int num1;
    int num2;
} button_t;

#define MAX_VALUE 65535
#define MAX_BUTTONS 16

// poor man's hash map
bool g_possible[MAX_VALUE] = { false };

int button_append(int value, int op_value) {
    char buff[16] = { '\0' };
    int ret = -1;
    snprintf(buff, 16, "%d%d", value, op_value);
    ret = atoi(buff);
    return ret;
}

int button_multiply(int value, int op_value) {
    return value * op_value;
}

int button_divide(int value, int op_value) {
    return value / op_value;
}

int button_replace(int value, int op_value1, int op_value2) {
    char buff[16] = { '\0' };
    int ret = -1;
    snprintf(buff, 16, "%d", value);
    for (int i = 0; i < sizeof(buff); i++) {
        if (buff[i] == 0x30 + op_value1) {
            buff[i] = 0x30 + op_value2;
        }
    }
    ret = atoi(buff);
    return ret;
}

int button_octal(int value) {
    char buff[16] = { '\0' };
    int ret = -1;
    snprintf(buff, 16, "%o", value);
    ret = atoi(buff);
    return ret;
}

int button_backspace(int value) {
    char buff[16] = { '\0' };
    int ret = -1;
    snprintf(buff, 16, "%d", value);
    for (int i = 0; i < sizeof(buff); i++) {
        if (buff[i] == 0x0) {
            buff[i-1] = 0x0;
        }
    }
    ret = atoi(buff);
    return ret;
}

int check_buttons(int value, int button_idx, button_t** buttons, int button_ct, int depth, bool debug) {
    int ret = FAILURE;
    // base case
    if (depth > 3) {
        ret = SUCCESS;
        goto cleanup;
    }

    int new_value = value;

    // do the button operation
    if (button_idx >= 0) {  // accept a -1 to start / skip to the recurse step
        switch (buttons[button_idx]->op) {
            case APPEND:
                new_value = button_append(value, buttons[button_idx]->num1);
                break;
            case MULTIPLY:
                new_value = button_multiply(value, buttons[button_idx]->num1);
                break;
            case DIVIDE:
                new_value = button_divide(value, buttons[button_idx]->num1);
                break;
            case REPLACE:
                new_value = button_replace(value, buttons[button_idx]->num1, buttons[button_idx]->num2);
                break;
            case OCTAL:
                new_value = button_octal(value);
                break;
            case BACKSPACE:
                new_value = button_backspace(value);
                break;
        }
    }

    // update the list
    if (!g_possible[new_value]) {
        PRINT("New possible: %d\n", new_value);
        g_possible[new_value] = true;
    }

    // recurse
    for (int i = 0; i < button_ct; i++) {
        TRY(check_buttons(new_value, i, buttons, button_ct, depth+1, debug));
    }

    ret = SUCCESS;
cleanup:
    return ret;
}

int day5(char* input, int* ret_ptr, bool debug) {
    int ret = FAILURE;
    int val = 0;
    button_t* buttons[MAX_BUTTONS] = { NULL };
    button_t* this_button = NULL;
    int button_ct = 0;

    // make the list of buttons (assumes single digits, I think that's right)
    while (*input) {
        // there won't be a space first loop
        if (input[0] == ' ') {
            input++;
        }
        input++; // skip '['
        button_ct++;
        if (button_ct > MAX_BUTTONS) {
            THROW("More buttons than alowed max");
        }
        this_button = CALLOC(sizeof(button_t));
        buttons[button_ct-1] = this_button;
        switch (*input) {
            case '*':
                this_button->op = MULTIPLY;
                this_button->num1 = input[1] - 0x30;  // past the '*'
                input += 3;  // advance past "*A]"
                break;
            case '/':
                this_button->op = DIVIDE;
                this_button->num1 = input[1] - 0x30;  // past the '*'
                input += 3;  // advance past "*A]"
                break;
            case 'o':
                this_button->op = OCTAL;
                input += 4;  // advance past "oct]"
                break;
            case 'b':
                this_button->op = BACKSPACE;
                input += 5;  // advance past "bksp]"
                break;
            default:
                // number, if append or replace
                if (input[1] == ']') {
                    this_button->op = APPEND;
                    this_button->num1 = input[0] - 0x30;
                    input += 2; // advance past "A]"
                } else {
                    this_button->op = REPLACE;
                    this_button->num1 = input[0] - 0x30;
                    this_button->num2 = input[3] - 0x30;  // past the A->
                    input += 5; // advance past "A->B]"
                }
        }
        PRINT("Created a button with op %d, num1 %d, num2 %d\n", this_button->op, this_button->num1, this_button->num2);
    }

    // check every combination of buttons
    TRY(check_buttons(0, -1, buttons, button_ct, 0, debug));

    for (int i = 0; i < MAX_VALUE; i++) {
        if (g_possible[i]) {
            val += i;
        }
    }

    *ret_ptr = val;
    ret = SUCCESS;
cleanup:
    for (int i = 0; i < button_ct; i++) {
        FREE(buttons[i]);
    }
    return ret;
}

int day5_part2(char* input, int* ret_ptr, bool debug) {
    int ret = FAILURE;
    *ret_ptr = -1;
    PRINT("NOT YET IMPLEMENTED");
    return ret;
}
