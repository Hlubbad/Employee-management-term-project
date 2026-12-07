// this file contains the functions for the project

#include "employee.h"
#include <stdio.h>

#include "../include/employee.h"

void print_name(struct name n)
{
    printf("Name: %s %s\n", n.first, n.last);
}

void print_address(struct address a)
{
    printf("Address: %s\n", a.line);
    printf("City: %s\n", a.city);
    printf("Country: %s\n", a.country);
    printf("ZIP: %s\n", a.zip);
}