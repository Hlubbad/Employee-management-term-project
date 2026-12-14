#include <stdio.h>
#include <string.h>
#include "../include/database.h"
#include "../include/employee.h"

int main(void)
{
    Database *database = create_database();

    if (database == NULL)
    {
        printf("Failed to create database.\n");
        return 1;
    }

    printf("Starting count: %d\n", get_count(database));
    printf("Starting capacity: %d\n", database->capacity);

    for (int i = 0; i < 20; i++)
    {
        Employee employee = {0};

        employee.id = i + 1;

        strcpy(employee.name.first, "Test");
        strcpy(employee.name.last, "Employee");

        strcpy(employee.address.line, "Test Street");
        strcpy(employee.address.city, "Baku");
        strcpy(employee.address.country, "Azerbaijan");
        strcpy(employee.address.zip, "AZ1000");

        employee.hire_date.day = 14;
        employee.hire_date.month = 12;
        employee.hire_date.year = 2026;

        employee.department = IT;
        employee.status = ACTIVE;

        employee.salary = 1000 + i * 100;

        strcpy(employee.email, "test@example.com");
        strcpy(employee.phone, "0501234567");

        if (add_employee(database, employee) == 0)
        {
            printf("Failed to add employee %d\n", i + 1);
        }

        printf("Count: %d, Capacity: %d\n",
               get_count(database), database->capacity);
    }

    free_database(database);
    return 0;
}