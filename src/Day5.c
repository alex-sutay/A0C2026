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

#define MAX_VALUE 10000  // now we know, max of 4 digits
#define MAX_BUTTONS 16

// poor man's hash set
bool g_possible[MAX_VALUE] = { false };
bool g_possible_dirty = false;
// originally I was planning on adding a tracker for states we've checked for efficiency.
// now we'll need it so we know when to stop.
bool g_checking[MAX_VALUE] = { false };

int button_append(int value, int op_value) {
    char buff[16] = { '\0' };
    int ret = -1;
    snprintf(buff, 16, "%d%d", value, op_value);
    ret = atoi(buff);
    if (ret >= MAX_VALUE) {
        return value;
    }
    return ret;
}

int button_multiply(int value, int op_value) {
    int ret = value * op_value;
    if (ret >= MAX_VALUE) {
        return value;
    }
    return ret;
}

int button_divide(int value, int op_value) {
    int ret =  value / op_value;
    if (ret >= MAX_VALUE) {
        return value;
    }
    return ret;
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
    if (ret >= MAX_VALUE) {
        return value;
    }
    return ret;
}

int button_octal(int value) {
    char buff[16] = { '\0' };
    int ret = -1;
    snprintf(buff, 16, "%o", value);
    ret = atoi(buff);
    if (ret >= MAX_VALUE) {
        return value;
    }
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
    if (ret >= MAX_VALUE) {
        return value;
    }
    return ret;
}

int check_buttons(int value, int button_idx, button_t** buttons, int button_ct, int depth, int max_depth, bool debug) {
    int ret = FAILURE;
    // base case (we are past max depth, or we're already checking pressing this button from this value)
    // checking the check list only makes sense for infinite checks
    if ((max_depth > 0 && depth > max_depth)) {
        ret = SUCCESS;
        goto cleanup;
    }

    int new_value = value;

    // do the button operation
    if (button_idx >= 0) {  // accept a -1 to start / skip to the recurse step
        // marking this as being checked
        g_checking[value] = true;
        PRINT("Set checking for idx %d value %d\n", button_idx, value);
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

    // don't recurse if we are in infinite mode and we've seen this number before
    if (max_depth <= 0 && g_checking[new_value]) {
        PRINT("returning because we've already tried (or are trying) value %d", new_value);
        return SUCCESS;
    }

    // update the list
    PRINT("New possible: %d\n", new_value);
    g_possible[new_value] = true;

    // recurse
    for (int i = 0; i < button_ct; i++) {
        TRY(check_buttons(new_value, i, buttons, button_ct, depth+1, max_depth, debug));
    }

    ret = SUCCESS;
cleanup:
    return ret;
}

int make_button_list(char* input, button_t** buttons, int* ret_button_ct, bool debug) {
    int ret = FAILURE;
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

    *ret_button_ct = button_ct;
    ret = SUCCESS;
cleanup:
    return ret;
}

int day5(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    int val = 0;
    button_t* buttons[MAX_BUTTONS] = { NULL };
    int button_ct = 0;

    // since it's shared part 1 and part 2, if it's dirty clean it
    if (g_possible_dirty) {
        memset(g_possible, 0, MAX_VALUE * sizeof(bool));
    }

    // make the button list
    TRY(make_button_list(input, buttons, &button_ct, debug));

    // check every combination of buttons
    TRY(check_buttons(0, -1, buttons, button_ct, 0, 3, debug));

    for (int i = 0; i < MAX_VALUE; i++) {
        if (g_possible[i]) {
            val += i;
        }
    }

    TRY(int_to_string(val, ret_ptr));
    ret = SUCCESS;
cleanup:
    g_possible_dirty = true;
    for (int i = 0; i < button_ct; i++) {
        FREE(buttons[i]);
    }
    return ret;
}

int day5_part2(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    int val = 0;
    button_t* buttons[MAX_BUTTONS] = { NULL };
    int button_ct = 0;

    // since it's shared part 1 and part 2, if it's dirty clean it
    if (g_possible_dirty) {
        memset(g_possible, 0, MAX_VALUE * sizeof(bool));
    }

    // make the button list
    TRY(make_button_list(input, buttons, &button_ct, debug));

    // check every combination of buttons
    TRY(check_buttons(0, -1, buttons, button_ct, 0, -1, debug));

    for (int i = 0; i < MAX_VALUE; i++) {
        if (g_possible[i]) {
            val += i;
        }
    }

    TRY(int_to_string(val, ret_ptr));
    ret = SUCCESS;
cleanup:
    g_possible_dirty = true;
    for (int i = 0; i < button_ct; i++) {
        FREE(buttons[i]);
    }
    return ret;
}
