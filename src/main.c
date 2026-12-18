#include "../include/database.h"
#include "../include/input.h"
#include <stdio.h>
#include "../include/storage.h"

// Function declarations.
void add_employee_menu(Database *database);
void show_all_employees(Database *database);

int main(void)
{
    // Create the employee database.
    Database *database = create_database();

    if (database == NULL)
    {
        printf("Could not create database.\n");
        return 1;
    }

    // Load the saved data
    if (load_database(database) == 0)
    {
        printf("Could not load employees.\n");
        free_database(database);
        return 1;
    }

    int choice;

    // Display the menu until the user chooses Exit.
    do
    {
        printf("\n=== Employee Management System ===\n");
        printf("1. Add employee\n");
        printf("2. Show all employees\n");
        printf("3. Show count\n");
        printf("0. Exit\n");

        choice = read_int("Choose an option: ");

        switch (choice)
        {
        case 1:
            add_employee_menu(database);
            break;

        case 2:
            show_all_employees(database);
            break;

        case 3:
            printf("Employee count: %d\n", get_count(database));
            break;

        case 0:
            // Save
            if (save_database(database) == 0)
            {
                printf("Could not save employees.\n");
            }

            printf("Exiting program.\n");
            break;

        default:
            printf("Invalid option.\n");
            break;
        }

    } while (choice != 0);

    // Release the allocated database memory.
    free_database(database);

    return 0;
}

void add_employee_menu(Database *database) // reading the employee information and adding to the database
{
    Employee employee = {0};

    do // Read employee id, positive.
    {
        employee.id = read_int("Enter employee ID: ");

        if (employee.id <= 0)
        {
            printf("ID must be positive.\n");
        }

    } while (employee.id <= 0);

    // Read the name
    if (read_required_text("Enter first name: ", employee.name.first,
                           sizeof(employee.name.first)) == 0)
    {
        return;
    }

    if (read_required_text("Enter last name: ", employee.name.last,
                           sizeof(employee.name.last)) == 0)
    {
        return;
    }

    // Read the address.
    if (read_required_text("Enter address line: ", employee.address.line,
                           sizeof(employee.address.line)) == 0)
    {
        return;
    }

    if (read_required_text("Enter city: ", employee.address.city,
                           sizeof(employee.address.city)) == 0)
    {
        return;
    }

    if (read_required_text("Enter country: ", employee.address.country,
                           sizeof(employee.address.country)) == 0)
    {
        return;
    }

    if (read_required_text("Enter ZIP code: ", employee.address.zip,
                           sizeof(employee.address.zip)) == 0)
    {
        return;
    }

    // Read the hire date.
    employee.hire_date.day = read_int("Enter hire day: ");
    employee.hire_date.month = read_int("Enter hire month: ");
    employee.hire_date.year = read_int("Enter hire year: ");

    // Display available departments.
    printf("\nDepartments:\n");
    printf("1. Human Resources\n");
    printf("2. IT\n");
    printf("3. Finance\n");
    printf("4. Marketing\n");
    printf("5. Sales\n");
    printf("6. Operations\n");

    int department_choice;

    do
    {
        department_choice = read_int("Choose department: ");

        if (department_choice < 1 || department_choice > 6)
        {
            printf("Invalid department. Try again.\n");
        }

    } while (department_choice < 1 || department_choice > 6);

    employee.department = (enum Department)(department_choice - 1);

    // Display available statuses.
    printf("\nStatuses:\n");
    printf("1. Active\n");
    printf("2. On Leave\n");
    printf("3. Suspended\n");
    printf("4. Resigned\n");
    printf("5. Terminated\n");

    int status_choice;

    do
    {
        status_choice = read_int("Choose status: ");

        if (status_choice < 1 || status_choice > 5)
        {
            printf("Invalid status. Try again.\n");
        }

    } while (status_choice < 1 || status_choice > 5);

    employee.status = (enum Status)(status_choice - 1);

    // Read the salary
    employee.salary = read_double("Enter salary: ");

    // Read email and phone
    if (read_email("Enter email: ", employee.email,
                   sizeof(employee.email)) == 0)
    {
        return;
    }

    if (read_phone("Enter phone: ", employee.phone,
                   sizeof(employee.phone)) == 0)
    {
        return;
    }

    // Add the employee to the database.
    if (add_employee(database, employee) == 1)
    {
        printf("Employee added.\n");
    }
    else
    {
        printf("Could not add employee.\n");
    }
}

// Displays all employees stored in the database.
void show_all_employees(Database *database)
{
    if (get_count(database) == 0)
    {
        printf("No employees found.\n");
        return;
    }

    for (int i = 0; i < get_count(database); i++)
    {
        printf("\n--- Employee %d ---\n", i + 1);

        print_employee(database->employees[i]);
    }
}