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

struct Name
{
    char first[32];
    char last[32];
};
struct Address
{
    char line[64];
    char city[32];
    char country[32];
    char zip[16];
};
struct Hire_date
{
    int day;
    int month;
    int year;
};
// Added enums and moved the employee structure below them.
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
typedef struct
{
    int id;
    struct Name name;
    struct Address address;
    struct Hire_date hire_date;
    enum Department department;
    enum Status status;
    double salary;
    char email[64];
    char phone[20];
} Employee;

void print_name(struct Name n);       // simple function for printing the name of the employee
void print_address(struct Address a); // simple function for printing the address of an employee

void print_employee(Employee employee); // labeling employee field

const char *department_to_string(enum Department department); // Returns the department name as text.

const char *status_to_string(enum Status status); // Returns the status name as text.

#endif
