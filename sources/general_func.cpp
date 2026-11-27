#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

#include "../headers/general_func.h"

//----------------------------------------------------------------------

onegin_t* ctor_onegin ()
{
    onegin_t *onegin_data = (onegin_t*) calloc (creating_one_strust, sizeof (onegin_t)); //TODO rename caps - creating_one_strust
    assert (onegin_data);

    return onegin_data;
}

//----------------------------------------------------------------------

void creating_pointers (onegin_t *onegin_data)
{
    assert (onegin_data); //TODO assert onegin_data->text

    measuring_the_number_lines (onegin_data);

    creation_pointers_onegin (onegin_data);
}

//----------------------------------------------------------------------

void measuring_the_number_lines (onegin_t *onegin_data)
{
    assert (onegin_data);
    assert (onegin_data->text);

    for (int i = 0; i < onegin_data->len; i++)
        if (onegin_data->text[i] == '\n') onegin_data->number_lines++;

    if (onegin_data->len > 0 && onegin_data->text[onegin_data->len - 1] != '\n')
        onegin_data->number_lines++;
}

//----------------------------------------------------------------------

void creation_pointers_onegin (onegin_t *onegin_data)
{
    int count = onegin_data->number_lines;
    onegin_data->pointers_to_lines = (pointers_start_end_t*) calloc (count ? count : 1, sizeof (pointers_start_end_t));
    assert (onegin_data->pointers_to_lines);

    char *start = onegin_data->text;
    char *limit = start + onegin_data->len;
    int line = 0;
    for (char *p = start; p < limit; p++)
    {
        if (*p != '\n' && p + 1 != limit) continue;
        char *end = *p == '\n' ? p : p + 1;
        if (end > start && end[-1] == '\r') end--;
        *end = '\0';
        onegin_data->pointers_to_lines[line++] = {start, end};
        start = p + 1;
    }
}

//----------------------------------------------------------------------

FILE* open_file (const char *file_name_input, const char *opening_mode)
{
    assert (file_name_input); //TODO assert

    FILE *file = fopen (file_name_input, opening_mode);
    assert (file);

    return file;
}

//----------------------------------------------------------------------

void freedom_of_memory (onegin_t *onegin_data)
{
    assert (onegin_data);
    assert (onegin_data->text);
    assert (onegin_data->pointers_to_lines);

    for (int i = 0; i < onegin_data->len; i++)
    {
        onegin_data->text[i] = TOXIC_VALUE;
    }

    for (int i = 0; i < onegin_data->number_lines; i++)
    {
        onegin_data->pointers_to_lines[i].pointers_to_lines_start = TOXIC_POINTER;
    }

    free (onegin_data->text);
    free (onegin_data->pointers_to_lines);
    free (onegin_data);
}

//----------------------------------------------------------------------


// запуск через make
