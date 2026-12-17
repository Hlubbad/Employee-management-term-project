#include "../include/database.h"
#include "../include/input.h"
#include <stdio.h>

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

// Reads employee information and adds it to the database.
void add_employee_menu(Database *database)
{
    // Will be implemented in Step 5.
    (void)database;

    printf("Add employee is not implemented yet.\n");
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