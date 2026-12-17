// this file contains the functions for the project

#include <stdio.h>
#include "../include/employee.h"

void print_name(struct Name n)
{
    printf("Name: %s %s\n", n.first, n.last);
}

void print_address(struct Address a)
{
    printf("Address: %s\n", a.line);
    printf("City: %s\n", a.city);
    printf("Country: %s\n", a.country);
    printf("ZIP: %s\n", a.zip);
}

const char *department_to_string(enum Department department)
{
    switch (department)
    {
    case HR:
        return "Human Resources";

    case IT:
        return "IT";

    case FINANCE:
        return "Finance";

    case MARKETING:
        return "Marketing";

    case SALES:
        return "Sales";

    case OPERATIONS:
        return "Operations";

    default:
        return "Unknown";
    }
}

const char *status_to_string(enum Status status)
{
    switch (status)
    {
    case ACTIVE:
        return "Active";

    case ON_LEAVE:
        return "On Leave";

    case SUSPENDED:
        return "Suspended";

    case RESIGNED:
        return "Resigned";

    case TERMINATED:
        return "Terminated";

    default:
        return "Unknown";
    }
}

// Prints every employee field with a label.
void print_employee(Employee employee)
{
    printf("ID: %d\n", employee.id);

    print_name(employee.name);

    print_address(employee.address);

    printf("Hire date: %02d/%02d/%04d\n",
           employee.hire_date.day,
           employee.hire_date.month,
           employee.hire_date.year);

    printf("Department: %s\n",
           department_to_string(employee.department));

    printf("Status: %s\n",
           status_to_string(employee.status));

    printf("Salary: %.2f\n", employee.salary);

    printf("Email: %s\n", employee.email);

    printf("Phone: %s\n", employee.phone);
}