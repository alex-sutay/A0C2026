#include <stdbool.h>

#include "Day1.h"
#include "Day2.h"
#include "Day3.h"
#include "Day4.h"
#include "Day5.h"
#include "Day6.h"
#include "Day7.h"
#include "Day8.h"
#include "Day9.h"
#include "Day10.h"
#include "Day11.h"

#define DAYS_SO_FAR 11

typedef int (*challenge_t)(char* input, char** ret_ptr, bool debug);

challenge_t challenges[DAYS_SO_FAR][2] = {
    {day1, day1_part2},
    {day2, day2_part2},
    {day3, day3_part2},
    {day4, day4_part2},
    {day5, day5_part2},
    {day6, day6_part2},
    {day7, day7_part2},
    {day8, day8_part2},
    {day9, day9_part2},
    {day10, day10_part2},
    {day11, day11_part2},
};

char input_files[DAYS_SO_FAR][16] = {
    "data/day1.txt",
    "data/day2.txt",
    "data/day3.txt",
    "data/day4.txt",
    "data/day5.txt",
    "data/day6.txt",
    "data/day7.txt",
    "data/day8.txt",
    "data/day9.txt",
    "data/day10.txt",
    "data/day11.txt",
};
