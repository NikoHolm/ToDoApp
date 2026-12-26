#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "database.h"

int main(void) {
    char choice[16];
    char title[256];
    char id_text[16];

    sqlite3 *db = databaseconnection();
    if (db == NULL) {
        return 1;
    }
    if (createTable(db) != 0) {
        sqlite3_close(db);
        return 1;
    }

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add task\n");
        printf("2. List tasks\n");
        printf("3. Delete task\n");
        printf("0. Quit\n");
        printf("Your choice: ");
        if (fgets(choice, sizeof(choice), stdin) == NULL) {
            break;
        }

        if (choice[0] == '0') {
            break;
        } else if (choice[0] == '1') {
            printf("Task name: ");
            if (fgets(title, sizeof(title), stdin) == NULL) {
                break;
            }
            title[strcspn(title, "\n")] = 0;  // Remove trailing newline

            if (strlen(title) == 0) {
                fprintf(stderr, "Invalid task name.\n");
            } else {
                add_todo(db, title);
            }
        } else if (choice[0] == '2') {
            list_todo(db);
            sleep(5);
        } else if (choice[0] == '3') {
            list_todo(db);
            printf("ID of task to delete: ");
            if (fgets(id_text, sizeof(id_text), stdin) == NULL) {
                break;
            }
            delete_todo(db, atoi(id_text));
        } else {
            fprintf(stderr, "Invalid choice.\n");
        }
        // Clear the terminal
        printf("\033[2J\033[H");
    }

    sqlite3_close(db);
    return 0;
}
