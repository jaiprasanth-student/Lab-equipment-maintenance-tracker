#include "input.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void discard_line_remainder(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard excess characters from the current input line. */
    }
}

int input_read_int(const char *prompt, int minimum, int maximum, int *value)
{
    char line[128];
    char *end;
    long parsed;

    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            discard_line_remainder();
        }

        end = NULL;
        parsed = strtol(line, &end, 10);
        if (end == line) {
            printf("Please enter a whole number.\n");
            continue;
        }
        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0') {
            printf("Invalid number. Do not add letters or symbols.\n");
            continue;
        }
        if (parsed < minimum || parsed > maximum) {
            printf("Enter a value from %d to %d.\n", minimum, maximum);
            continue;
        }
        *value = (int)parsed;
        return 1;
    }
}

int input_read_text(const char *prompt, char *buffer, size_t capacity)
{
    size_t length;
    char *start;

    if (capacity < 2) {
        return 0;
    }

    for (;;) {
        printf("%s", prompt);
        if (fgets(buffer, (int)capacity, stdin) == NULL) {
            return 0;
        }

        length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[--length] = '\0';
        } else if (!feof(stdin)) {
            /*
             * A field containing exactly capacity - 1 characters fills the
             * fgets buffer without storing the newline. Read one more
             * character to distinguish that valid case from an overlong line.
             */
            int next = getchar();
            if (next == '\r') {
                next = getchar();
            }
            if (next != '\n' && next != EOF) {
                discard_line_remainder();
                printf("Input is too long. Please try again.\n");
                continue;
            }
        }
        if (length > 0 && buffer[length - 1] == '\r') {
            buffer[--length] = '\0';
        }

        start = buffer;
        while (*start != '\0' && isspace((unsigned char)*start)) {
            start++;
        }
        if (*start == '\0') {
            printf("This field cannot be empty. Please try again.\n");
            continue;
        }
        if (start != buffer) {
            memmove(buffer, start, strlen(start) + 1);
        }
        return 1;
    }
}

int input_read_date(const char *prompt, char date[11])
{
    int i;
    for (;;) {
        if (!input_read_text(prompt, date, 11)) {
            return 0;
        }
        if (strlen(date) == 10 && date[4] == '-' && date[7] == '-') {
            for (i = 0; i < 10; i++) {
                if (i != 4 && i != 7 && !isdigit((unsigned char)date[i])) {
                    break;
                }
            }
            if (i == 10) {
                return 1;
            }
        }
        printf("Use the date format YYYY-MM-DD, for example 2026-12-19.\n");
    }
}

int input_read_time_slot(const char *prompt, char slot[24])
{
    int i;
    for (;;) {
        if (!input_read_text(prompt, slot, 24)) {
            return 0;
        }
        if (strlen(slot) == 11 && slot[2] == ':' && slot[5] == '-' &&
            slot[8] == ':') {
            for (i = 0; i < 11; i++) {
                if (i != 2 && i != 5 && i != 8 &&
                    !isdigit((unsigned char)slot[i])) {
                    break;
                }
            }
            if (i == 11) {
                int startHour = (slot[0] - '0') * 10 + slot[1] - '0';
                int startMinute = (slot[3] - '0') * 10 + slot[4] - '0';
                int endHour = (slot[6] - '0') * 10 + slot[7] - '0';
                int endMinute = (slot[9] - '0') * 10 + slot[10] - '0';
                int startTotal = startHour * 60 + startMinute;
                int endTotal = endHour * 60 + endMinute;
                if (startHour < 24 && endHour < 24 && startMinute < 60 &&
                    endMinute < 60 && endTotal > startTotal) {
                    return 1;
                }
            }
        }
        printf("Use HH:MM-HH:MM, for example 09:00-10:00.\n");
    }
}
