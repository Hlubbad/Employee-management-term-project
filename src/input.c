#include "../include/input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

// Reads text safely and returns 1 on success or 0 on failure.
int read_text(const char *prompt, char *text, int size)
{
    // Check whether the buffer is valid.
    if (text == NULL || size < 2)
    {
        return 0;
    }

    while (1)
    {
        printf("%s", prompt);

        // Check whether reading was successful.
        if (fgets(text, size, stdin) == NULL)
        {
            return 0;
        }

        int length = strlen(text);

        // Remove the newline character.
        if (length > 0 && text[length - 1] == '\n')
        {
            text[length - 1] = '\0';
            return 1;
        }

        int c = getchar();

        // Accept input that fits exactly into the array.
        if (c == '\n' || c == EOF)
        {
            return 1;
        }

        // Discard the remaining characters of long input.
        while (c != '\n' && c != EOF)
        {
            c = getchar();
        }

        printf("Input is too long. Try again.\n");
    }
}

// Reads and returns a valid integer.
int read_int(const char *prompt)
{
    char text[100];
    char *end;
    long number;

    while (1)
    {
        if (read_text(prompt, text, sizeof(text)) == 0)
        {
            printf("Failed to read input.\n");
            exit(EXIT_FAILURE);
        }

        // Reset the error indicator before conversion.
        errno = 0;

        number = strtol(text, &end, 10);

        // Check the conversion and integer limits.
        if (end != text && *end == '\0' &&
            errno == 0 &&
            number >= INT_MIN && number <= INT_MAX)
        {
            return (int)number;
        }

        printf("Invalid integer. Try again.\n");
    }
}

// Reads and returns a valid decimal number.
double read_double(const char *prompt)
{
    char text[100];
    char *end;
    double number;

    while (1)
    {
        if (read_text(prompt, text, sizeof(text)) == 0)
        {
            printf("Failed to read input.\n");
            exit(EXIT_FAILURE);
        }

        // Reset the error indicator before conversion.
        errno = 0;

        number = strtod(text, &end);

        // Check the conversion and allowed characters.
        if (end != text && *end == '\0' &&
            errno == 0 &&
            strspn(text, "0123456789.+-") == strlen(text))
        {
            return number;
        }

        printf("Invalid decimal number. Try again.\n");
    }
}

// Reads and validates a phone number.
int read_phone(const char *prompt, char *phone, int size)
{
    while (1)
    {
        if (read_text(prompt, phone, size) == 0)
        {
            return 0;
        }

        // Check whether the phone number is valid.
        if (validate_phone(phone) == 1)
        {
            return 1;
        }

        printf("Invalid phone number. Try again.\n");
    }
}

// Reads and validates an email address.
int read_email(const char *prompt, char *email, int size)
{
    while (1)
    {
        if (read_text(prompt, email, size) == 0)
        {
            return 0;
        }

        // Check whether the email address is valid.
        if (validate_email(email) == 1)
        {
            return 1;
        }

        printf("Invalid email address. Try again.\n");
    }
}

// Checks whether a phone number contains 7 to 15 digits.
int validate_phone(const char *phone)
{
    if (phone == NULL)
    {
        return 0;
    }

    int length = strlen(phone);

    // Check the length of the phone number.
    if (length < 7 || length > 15)
    {
        return 0;
    }

    // Check whether every character is a digit.
    for (int i = 0; i < length; i++)
    {
        if (phone[i] < '0' || phone[i] > '9')
        {
            return 0;
        }
    }

    return 1;
}

// Checks whether an email contains one @ with text on both sides.
int validate_email(const char *email)
{
    if (email == NULL)
    {
        return 0;
    }

    int length = strlen(email);
    int at_count = 0;
    int at_position = -1;

    // Search for the @ character and reject whitespace.
    for (int i = 0; i < length; i++)
    {
        if (email[i] == ' ' || email[i] == '\t' || email[i] == '|')
        {
            return 0;
        }

        if (email[i] == '@')
        {
            at_count++;
            at_position = i;
        }
    }

    // Check that there is exactly one @.
    if (at_count != 1)
    {
        return 0;
    }

    // Check that there is text on both sides of @.
    if (at_position == 0 || at_position == length - 1)
    {
        return 0;
    }

    return 1;
}

// Reads text until it is valid.
int read_required_text(const char *prompt, char *text, int size)
{
    while (1)
    {
        if (read_text(prompt, text, size) == 0)
        {
            return 0;
        }

        if (text[0] == '\0' || strchr(text, '|') != NULL)
        {
            printf("This field cannot be empty or contain '|'.\n");
        }
        else
        {
            return 1;
        }
    }
}