#include <stdbool.h>

#include "Day1.h"
#include "Day2.h"

#define DAYS_SO_FAR 2

typedef int (*challenge_t)(char* input, int* ret_ptr, bool debug);

challenge_t challenges[DAYS_SO_FAR][2] = {
    {day1, day1_part2},
    {day2, day2_part2},
};

char input_files[DAYS_SO_FAR][1024] = {
    "data/day1.txt",
    "data/day2.txt"
};
