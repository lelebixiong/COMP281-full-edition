#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Maximum length of a token read from input, including the null terminator. */

#define MAX_TOKEN_LENGTH  102   /* token buffer size */
#define MAX_WORD_LENGTH   31    /* max stored word length */
#define INITIAL_CAPACITY  10
#define GROWTH_FACTOR     2

struct WordCount
{
    char *word;   /* Dynamically allocated string for the word. */
    int count;    /* Count of occurrences of the word. */
};

int is_alpha(char ch);
int is_separator(char ch);
char to_lowercase(char ch);

void clean_word(char source[], char result[]);
int find_word(struct WordCount words[], int size, char word[]);
void add_word(struct WordCount **words, int *size, int *capacity, char word[]);
void sort_words(struct WordCount words[], int size);
void free_words(struct WordCount words[], int size);

/*
 * Read text until EOF, split it into tokens, clean each token by
 * removing non-alpha characters and converting letters to lowercase,
 * count unique words, sort them alphabetically, print the results,
 * and free all allocated memory.
 */
int main(void)
{
    char ch;
    char token[MAX_TOKEN_LENGTH];
    char clean[MAX_WORD_LENGTH];

    int token_length;
    struct WordCount *words;
    int size;
    int capacity;
    int i;

    capacity = INITIAL_CAPACITY;
    size = 0;
    token_length = 0;

    /* Allocate initial space for the word list. */
    words = malloc(capacity * sizeof(struct WordCount));
    if (words == NULL)
    {
        return 1;
    }

    /* Read input one character at a time and build each token. */
    while (scanf("%c", &ch) == 1)
    {
        if (is_separator(ch) == 1)
        {
            if (token_length > 0)
            {
                token[token_length] = '\0';

                /* Clean the token before counting it. */
                clean_word(token, clean);
                if (strlen(clean) > 0)
                {
                    add_word(&words, &size, &capacity, clean);
                }

                token_length = 0;
            }
        }
        else
        {
            /* Store token characters within the buffer limit. */
            if (token_length < MAX_TOKEN_LENGTH - 1)
            {
                token[token_length] = ch;
                token_length++;
            }
        }
    }

    /* Process the last token if EOF ends the input. */
    if (token_length > 0)
    {
        token[token_length] = '\0';
        clean_word(token, clean);

        if (strlen(clean) > 0)
        {
            add_word(&words, &size, &capacity, clean);
        }
    }

    /* Sort words alphabetically with our own function. */
    sort_words(words, size);

    for (i = 0; i < size; i++)
    {
        printf("%s => %d\n", words[i].word, words[i].count);
    }

    free_words(words, size);
    return 0;
}

/* Return 1 if ch is a letter, otherwise 0. */
int is_alpha(char ch)
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

/* Return 1 if ch is a separator. */
int is_separator(char ch)
{
    return (ch == ' ' || ch == ',' || ch == '.' || ch == '\n' || ch == '\r' || ch == '\t');
}

/* Convert an uppercase letter to lowercase. */
char to_lowercase(char ch)
{
    if (ch >= 'A' && ch <= 'Z')
    {
        return ch - 'A' + 'a';
    }
    return ch;
}

/* Keep letters only and convert them to lowercase. */
void clean_word(char source[], char result[])
{
    int i;
    int j;

    i = 0;
    j = 0;

    while (source[i] != '\0')
    {
        if (is_alpha(source[i]) == 1)
        {
            if (j < MAX_WORD_LENGTH - 1)
            {
                result[j] = to_lowercase(source[i]);
                j++;
            }
        }
        i++;
    }

    result[j] = '\0';
}

/* Find a word in the current list. */
int find_word(struct WordCount words[], int size, char word[])
{
    int i;

    for (i = 0; i < size; i++)
    {
        if (strcmp(words[i].word, word) == 0)
        {
            return i;
        }
    }

    return -1;
}

/*
 * Add a word to the list.
 * If it already exists, increase its count.
 * Otherwise, append a new entry.
 */
void add_word(struct WordCount **words, int *size, int *capacity, char word[])
{
    int index;
    struct WordCount *temp_ptr;

    index = find_word(*words, *size, word);

    if (index != -1)
    {
        (*words)[index].count++;
        return;
    }

    if (*size == *capacity)
    {
        int new_capacity;
        
        /* Grow the array when it is full. */
        new_capacity = (*capacity) * GROWTH_FACTOR;

        /* Use a temporary pointer before updating the array. */
        temp_ptr = realloc(*words, new_capacity * sizeof(struct WordCount));
        if (temp_ptr == NULL)
        {
            return;
        }

        *words = temp_ptr;
        *capacity = new_capacity;
    }

    /* Allocate exact space for the new word. */
    (*words)[*size].word = malloc((strlen(word) + 1) * sizeof(char));
    if ((*words)[*size].word == NULL)
    {
        return;
    }

    strcpy((*words)[*size].word, word);
    (*words)[*size].count = 1;
    (*size)++;
}

/* Sort the words alphabetically using bubble sort. */
void sort_words(struct WordCount words[], int size)
{
    int i;
    int j;
    struct WordCount temp;

    for (i = 0; i < size - 1; i++)
    {
        for (j = 0; j < size - 1 - i; j++)
        {
            if (strcmp(words[j].word, words[j + 1].word) > 0)
            {
                temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

/* Free all allocated memory. */
void free_words(struct WordCount words[], int size)
{
    int i;

    for (i = 0; i < size; i++)
    {
        free(words[i].word);
    }
    free(words);
}