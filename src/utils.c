#include <stdio.h>
#include <string.h>

#include "utils.h"

#define BUFF_ALLOC_UNIT 1024

int read_file(char* path, char** ret_ptr) {
    int ret = FAILURE;
    char ch = '\0';
    FILE *fp = NULL;
    int cur_buff_size = BUFF_ALLOC_UNIT;
    char* buff = malloc(cur_buff_size);
    int count = 0;

    fopen_s(&fp, path, "r");

    if (fp == NULL) {
        THROW("Unable to open file.");
    }

    while ((ch = fgetc(fp)) != EOF) {
        if (count >= cur_buff_size) {
            cur_buff_size += BUFF_ALLOC_UNIT;
            buff = realloc(buff, cur_buff_size);
        }
        buff[count++] = ch;
    }

    buff[count] = '\0';

    ret = SUCCESS;
    *ret_ptr = buff;
    buff = NULL;
cleanup:
    FREE(fp);
    FREE(buff);
    return ret;
}

int read_input_no_newline(char* input, int input_size) {
    int ret = FAILURE;
    size_t len = 0;
    
    if (fgets(input, input_size, stdin) == NULL) {
        THROW("fgets() failed");
    }

    len = strlen(input);
    if (len > 0) {
        if (input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
    } else {
        THROW("got no input");
    }

    ret = SUCCESS;
cleanup:
    return ret;
}
