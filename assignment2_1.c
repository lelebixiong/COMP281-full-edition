#include <stdio.h>

#define MIN_RUN_LENGTH     3
#define ENCODED_RUN_LENGTH 5
#define HEX_BASE           16
#define BUFFER_SIZE        5

int is_hex_digit(char ch);
int hex_value(char ch);

void compress_or_report(int report_only);
void expand_data(void);

/* Helpers for the 5-character circular buffer used by the decoder. */
char get_buffer_char(char buffer[], int start, int position);
void remove_from_buffer(int *start, int *length, int amount);

/* Read the command from the first line of input, discard the rest of that line. */
int main(void)
{
    char command;
    char ch;

    if (scanf("%c", &command) != 1)
    {
        return 0;
    }

    /* Discard the rest of the first line. */
    while (scanf("%c", &ch) == 1)
    {
        if (ch == '\n')
        {
            break;
        }
    }

    if (command == 'C')
    {
        compress_or_report(0);
    }
    else if (command == 'R')
    {
        compress_or_report(1);
    }
    else if (command == 'E')
    {
        expand_data();
    }

    return 0;
}

/* Return 1 if ch is an uppercase hexadecimal digit, otherwise 0. */
int is_hex_digit(char ch)
{
    if (ch >= '0' && ch <= '9')
    {
        return 1;
    }
    if (ch >= 'A' && ch <= 'F')
    {
        return 1;
    }
    return 0;
}

/* Convert an uppercase hex digit to its integer value. */
int hex_value(char ch)
{
    if (ch >= '0' && ch <= '9')
    {
        return ch - '0';
    }
    return ch - 'A' + 10;
}

/*
 * If report_only == 0, output compressed data.
 * If report_only == 1, output only the compression percentage.
 */
void compress_or_report(int report_only)
{
    char current_char;
    char next_char;
    int count;
    int original_size;
    int compressed_size;

    original_size = 0;
    compressed_size = 0;

    if (scanf("%c", &current_char) != 1)
    {
        if (report_only == 1)
        {
            printf("0%%");
        }
        return;
    }

    count = 1;

    while (scanf("%c", &next_char) == 1)
    {
        /* Count consecutive identical characters. */
        if (next_char == current_char)
        {
            count++;
        }
        else
        {
            original_size = original_size + count;

            if (count >= MIN_RUN_LENGTH)
            {
                compressed_size = compressed_size + ENCODED_RUN_LENGTH;

                if (report_only == 0)
                {
                    printf("%c%c%c%02X",
                           current_char, current_char, current_char, count);
                }
            }
            else
            {
                int i;

                compressed_size = compressed_size + count;

                if (report_only == 0)
                {
                    for (i = 0; i < count; i++)
                    {
                        printf("%c", current_char);
                    }
                }
            }

            current_char = next_char;
            count = 1;
        }
    }

    /* Output the final run. */
    original_size = original_size + count;

    if (count >= MIN_RUN_LENGTH)
    {
        compressed_size = compressed_size + ENCODED_RUN_LENGTH;

        if (report_only == 0)
        {
            printf("%c%c%c%02X",
                   current_char, current_char, current_char, count);
        }
    }
    else
    {
        int i;

        compressed_size = compressed_size + count;

        if (report_only == 0)
        {
            for (i = 0; i < count; i++)
            {
                printf("%c", current_char);
            }
        }
    }

    if (report_only == 1)
    {
        if (original_size == 0)
        {
            printf("0%%");
        }
        else
        {
            printf("%d%%",
                   ((original_size - compressed_size) * 100) / original_size);
        }
    }
}

/* Expand compressed ASCII art. */
void expand_data(void)
{
    char buffer[BUFFER_SIZE];
    char ch;
    char first_char;
    char second_char;
    char third_char;
    char fourth_char;
    char fifth_char;
    int start;
    int length;
    int value;
    int i;

    start = 0;
    length = 0;

    while (scanf("%c", &ch) == 1)
    {
        buffer[(start + length) % BUFFER_SIZE] = ch;
        length++;

        while (length >= MIN_RUN_LENGTH)
        {
            first_char = get_buffer_char(buffer, start, 0);
            second_char = get_buffer_char(buffer, start, 1);
            third_char = get_buffer_char(buffer, start, 2);

            if (first_char == second_char && second_char == third_char)
            {
                if (length < ENCODED_RUN_LENGTH)
                {
                    /* Need two more characters before deciding. */
                    break;
                }

                fourth_char = get_buffer_char(buffer, start, 3);
                fifth_char = get_buffer_char(buffer, start, 4);

                if (is_hex_digit(fourth_char) == 1 &&
                    is_hex_digit(fifth_char) == 1)
                {
                    value = (hex_value(fourth_char) * HEX_BASE)
                            + hex_value(fifth_char);

                    for (i = 0; i < value; i++)
                    {
                        printf("%c", first_char);
                    }

                    remove_from_buffer(&start, &length, ENCODED_RUN_LENGTH);
                }
                else
                {
                    /* Not an encoded run, so output one character. */
                    printf("%c", first_char);
                    remove_from_buffer(&start, &length, 1);
                }
            }
            else
            {
                printf("%c", first_char);
                remove_from_buffer(&start, &length, 1);
            }
        }
    }

    /* Output any characters left in the buffer. */
    for (i = 0; i < length; i++)
    {
        printf("%c", get_buffer_char(buffer, start, i));
    }
}

/* Return the character at a logical position in the circular buffer. */
char get_buffer_char(char buffer[], int start, int position)
{
    return buffer[(start + position) % BUFFER_SIZE];
}

/* Remove amount characters from the front of the circular buffer. */
void remove_from_buffer(int *start, int *length, int amount)
{
    *start = (*start + amount) % BUFFER_SIZE;
    *length = *length - amount;
}