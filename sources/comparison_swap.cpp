#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

#include "../headers/comparison_swap.h"

//----------------------------------------------------------------------

void sort_strings_in_ascending_order (onegin_t *onegin_data) //TODO stack to friday
{
    assert (onegin_data); //TODO assert

    for (int j = 0; j < onegin_data->number_lines; j++)
    {
        for (int i = 0; i < onegin_data->number_lines - j - 1; i++)
        {
            comparing_and_replacing_strings (onegin_data, i);
        }
    }
}

//----------------------------------------------------------------------

void comparing_and_replacing_strings (onegin_t *onegin_data, int comparable)
{
    assert (onegin_data);
    assert (onegin_data->pointers_to_lines);

    if (reverse_comparator (onegin_data->pointers_to_lines[comparable].pointers_to_lines_start, onegin_data->pointers_to_lines[comparable + 1].pointers_to_lines_start, onegin_data->pointers_to_lines[comparable].pointers_to_lines_end, onegin_data->pointers_to_lines[comparable + 1].pointers_to_lines_end) > 0 )
    {
        swap_pointers_line (onegin_data, comparable);
    }
}

//----------------------------------------------------------------------

void swap_pointers_line (onegin_t *onegin_data, int comparable) //TODO rename comparable
{
    pointers_start_end_t temporary = onegin_data->pointers_to_lines[comparable];
    onegin_data->pointers_to_lines[comparable] = onegin_data->pointers_to_lines[comparable + 1];
    onegin_data->pointers_to_lines[comparable + 1] = temporary;
}

//----------------------------------------------------------------------

int reverse_comparator (char *line_1_start, char *line_2_start, char *line_1_end, char *line_2_end)
{
    const char *ignored = " ,?! .:";
    while (true)
    {
        while (line_1_end > line_1_start && strchr (ignored, line_1_end[-1])) line_1_end--;
        while (line_2_end > line_2_start && strchr (ignored, line_2_end[-1])) line_2_end--;
        if (line_1_end == line_1_start || line_2_end == line_2_start)
            return (line_1_end != line_1_start) - (line_2_end != line_2_start);

        unsigned char left = *--line_1_end;
        unsigned char right = *--line_2_end;
        if (left != right) return left - right;
    }
}
