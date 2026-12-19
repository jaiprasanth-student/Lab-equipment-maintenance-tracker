#ifndef LABCARE_INPUT_H
#define LABCARE_INPUT_H

#include <stddef.h>

int input_read_int(const char *prompt, int minimum, int maximum, int *value);
int input_read_text(const char *prompt, char *buffer, size_t capacity);
int input_read_date(const char *prompt, char date[11]);
int input_read_time_slot(const char *prompt, char slot[24]);

#endif
