#include<cs50.h>
#include<ctype.h>
#include<stdbool.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include "dictionary.h"


#define N 200003u
cl

typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
}
node;


static node *table[N];

static unsigned int word_count = 0;


unsigned int hash(const char *word)
{

    unsigned long h = 1469598103934665603UL;
    const unsigned long MULT = 1099511628211UL;

    for (const char *p = word; *p != '\0'; p++)
    {
        char c = *p;

        if (c >= 'A' && c <= 'Z')
        {
            c = c - 'A' + 'a';
        }


        h = (h ^ (unsigned char)c) * MULT;
    }

    return (unsigned int)(h % N);
}


bool load(const char *dictionary)
{

    for (unsigned int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }

    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        return false;
    }

    char buffer[LENGTH + 2];

    while (fscanf(file, "%45s", buffer) == 1)
    {

        node *new_node = malloc(sizeof(node));
        if (new_node == NULL)
        {

            fclose(file);
            unload();
            return false;
        }


        strncpy(new_node->word, buffer, LENGTH + 1);
        new_node->word[LENGTH] = '\0';

        unsigned int index = hash(new_node->word);
        new_node->next = table[index];
        table[index] = new_node;

        word_count++;
    }

    fclose(file);
    return true;
}


unsigned int size(void)
{
    return word_count;
}


bool check(const char *word)
{
    if (word == NULL)
    {
        return false;
    }

    char lowered[LENGTH + 1];
    size_t len = strlen(word);
    if (len > LENGTH)
    {
        return false;
    }

    for (size_t i = 0; i <= len; i++)
    {
        lowered[i] = (char)tolower((unsigned char)word[i]);
    }

    unsigned int index = hash(lowered);
    for (node *cursor = table[index]; cursor != NULL; cursor = cursor->next)
    {
        if (strcmp(lowered, cursor->word) == 0)
        {
            return true;
        }
    }
    return false;
}


bool unload(void)
{
    for (unsigned int i = 0; i < N; i++)
    {
        node *cursor = table[i];
        while (cursor != NULL)
        {
            node *tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
        table[i] = NULL;
    }

    word_count = 0;
    return true;
}
