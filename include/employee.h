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

enum Department
{
    HR,
    IT,
    FINANCE,
    MARKETING,
    SALES,
    OPERATIONS
};

enum Status
{
    ACTIVE,
    ON_LEAVE,
    SUSPENDED,
    RESIGNED,
    TERMINATED
};
struct employee
{
    int id;
    struct name name;
    struct address address;
    struct hire_date hire_date;
    enum Department department;
    enum Status status;
    double salary;
    char email[64];
    char phone[20];
};

void print_name(struct name n);       // simple function for printing the name of the employee
void print_address(struct address a); // simple function for printing the address of an employee

#endif
