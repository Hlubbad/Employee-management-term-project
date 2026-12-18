#ifndef INPUT_H
#define INPUT_H

// Reads text safely and returns 1 on success or 0 on failure.
int read_text(const char *prompt, char *text, int size);

// Reads and returns a valid integer.
int read_int(const char *prompt);

// Reads and returns a valid decimal number.
double read_double(const char *prompt);

// Reads and validates a phone number.
int read_phone(const char *prompt, char *phone, int size);

// Reads and validates an email address.
int read_email(const char *prompt, char *email, int size);

// Checks whether a phone number is valid.
int validate_phone(const char *phone);

// Checks whether an email address is valid.
int validate_email(const char *email);

// Reads non empty text without the separator character.
int read_required_text(const char *prompt, char *text, int size);

#endif