#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

    printf("Mitä haluat tehdä?\n");
    printf("1. Lisää tehtävä\n");
    printf("2. Listaa tehtävät\n");
    printf("3. Poista tehtävä\n");
    printf("Valintasi: ");
    if (fgets(choice, sizeof(choice), stdin) == NULL) {
        fprintf(stderr, "Virhe syötteessä.\n");
        sqlite3_close(db);
        return 1;
    }

    int result = 0;

    if (choice[0] == '1') {

        printf("Anna tehtävän nimi: ");
        if (fgets(title, sizeof(title), stdin) == NULL) {
            fprintf(stderr, "Virhe syötteessä.\n");
            sqlite3_close(db);
            return 1;
        }
        title[strcspn(title, "\n")] = 0;  // Poistetaan rivinvaihto

        if (strlen(title) == 0) {
            fprintf(stderr, "Virheellinen tehtävän nimi.\n");
            result = 1;
        } else {
            result = add_todo(db, title);
        }

    } else if (choice[0] == '2') {
        result = list_todo(db);
    } else if (choice[0] == '3') {
        result = list_todo(db);
        printf("Anna poistettavan tehtävän ID: ");
        if (fgets(id_text, sizeof(id_text), stdin) == NULL) {
            fprintf(stderr, "Virhe syötteessä.\n");
            result = 1;
        } else {
            result = delete_todo(db, atoi(id_text));
        }
    } else {
        fprintf(stderr, "Virheellinen valinta.\n");
        result = 1;
    }

    sqlite3_close(db);
    return result;
}