#include <stdbool.h>
#include <stdio.h>
#include "utils.h"
#include "runner.h"


#define INPUT_BUFF_MAX 65535

int main() {
    int ret = FAILURE;
    char* input_data = NULL;
    bool debug = false;
    char* custom_path = NULL;
    char* custom_data = NULL;
    char input[5] = { '\0' };
    int day = 0;
    bool extra = false;
    int result = 0;
    bool cont = true;

    printf("Welcome to my Advent of Code 2026 solutions.\n\n");

    while (cont) {
        printf("Enter an option:\n\ns:\tView current settings\n"
               "d:\tToggle debug mode\np:\tEnter a new custom path for the data file\n"
               "c:\tEnter a custom data string (instead of a file)\nr:\tReset to default data file\n\n");
        for (int i = 1; i <= DAYS_SO_FAR; i++) {
            // building on windows moment.
            _printf_p("%1$d:\tRun day %1$d's challenge\n%1$da:\tRun day %1$d's second challenge\n\n", i);
        }
        printf("e: exit\n> ");

        TRY(read_input_no_newline(input, sizeof(input)));
        
        switch (input[0])
        {
        case 's':  // show
            printf("Input mode: %s\n\tdata: %s\nDebug mode: %s\n\n", 
                   custom_path ? "Custom data file path" : (custom_data ? "Custom data" : "Default file path"), 
                   custom_path ? custom_path : (custom_data ? custom_data : "(Default based on the day)"), 
                   debug ? "Enabled" : "Disabled");
            system("pause");
            break;
        case 'd':  // debug
            debug = !debug;
            break;
        case 'p':  // path
            FREE(custom_path);
            FREE(custom_data);
            custom_path = CALLOC(INPUT_BUFF_MAX);
            printf("custom path > ");
            TRY(read_input_no_newline(custom_path, INPUT_BUFF_MAX));
            break;
        case 'c':  // custom data
            FREE(custom_path);
            FREE(custom_data);
            custom_data = CALLOC(INPUT_BUFF_MAX);
            printf("custom data > ");
            TRY(read_input_no_newline(custom_data, INPUT_BUFF_MAX));
            break;
        case 'r':  // reset
            debug = false;
            FREE(custom_path);
            FREE(custom_data);
            break;
        case 'e':  // exit
            cont = false;
            break;
        default:  // either it's a day, or invalid
            day = atoi(input);  // will ignore the 'a'
            if (day < 1 || day > DAYS_SO_FAR) {
                printf("Invalid option.\n");
                break;
            }

            // get the data
            if (custom_data) {
                input_data = custom_data;
            } else {
                if (custom_path) {
                    TRY(read_file(custom_path, &input_data));
                    printf("after custom path");
                } else {
                    TRY(read_file(input_files[day-1], &input_data));
                }
            }

            // check if there's an extra 'a'
            extra = false;
            for (int i = 0; i < sizeof(input); i++) {
                if (input[i] == 'a') {
                    extra = true;
                }
            }

            // solve the challenge
            TRY(challenges[day-1][extra](input_data, &result, debug));
            printf("Result for day %d%s: %d\n\n", day, extra ? " bonus" : "", result);

            // clean up this run
            if (custom_data) {
                // don't free it yet, keep it for the user
                input_data = NULL;
            } else {
                FREE(input_data);
            }

            system("pause");
        }
    }
    
    ret = SUCCESS;
cleanup:
    FREE(input_data);
    FREE(custom_path);
    FREE(custom_data);
    return ret;
}
