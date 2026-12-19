#include <stdio.h>
#include <string.h>
#include "common.h"

void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining characters */
    }
}

int readInt(const char prompt[])
{
    int value, result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &value);

        if (result == 1) {
            clearInputBuffer();
            return value;
        }

        if (result == EOF) return 0;
        printf("Please enter a valid whole number.\n");
        clearInputBuffer();
    }
}

float readFloat(const char prompt[])
{
    float value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%f", &value);

        if (result == 1) {
            clearInputBuffer();
            return value;
        }

        if (result == EOF) return 0.0f;
        printf("Please enter a valid number.\n");
        clearInputBuffer();
    }
}

void readText(const char prompt[], char text[], int size)
{
    printf("%s", prompt);
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    } else {
        text[0] = '\0';
    }
}
