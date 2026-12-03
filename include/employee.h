#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
My attributes for the employee will be:
1. ID
2. Name (nested)
3. Address (nested)
4. Hire date (nested)
5. Department
6. status
7. Salary
8. Email
9. phone
*/

struct name
{
    char first[32];
    char last[32];
};
struct address
{
    char line[64];
    char city[32];
    char country[32];
    char zip[16];
};
struct hire_date
{
    int day;
    int month;
    int year;
};

#endif
