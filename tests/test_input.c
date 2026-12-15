#include "../include/input.h"
#include <stdio.h>

int main(void)
{
    char text[10];

    read_text("Enter text: ", text, sizeof(text));
    printf("Successfully read: %s\n", text);

    return 0;
}