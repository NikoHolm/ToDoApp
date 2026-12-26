#include <stdio.h>
#include <sqlite3.h>
#include "database.h"

int createTable(sqlite3 *db) {
    char *errMsg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS todos (id INTEGER PRIMARY KEY, text TEXT, done INTEGER)";
    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "Failed to create table: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }
    return 0;
}

sqlite3* databaseconnection(void) {
    sqlite3 *db;

    if (sqlite3_open("todo.db", &db) != SQLITE_OK) {
        printf("Failed to open database.\n");
        return NULL;
    }
    return db;
}

int databasequery(sqlite3 *db) {
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v3(db, "SELECT * FROM todos", -1, 0, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Query error: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        char x = (sqlite3_column_int(stmt, 2) == 1) ? 'X' : ' '; // Mark done tasks (column 2 == 1) with X, open tasks with a space
        printf("%d: %c %s\n", sqlite3_column_int(stmt, 0), x, sqlite3_column_text(stmt, 1));
    }
    sqlite3_finalize(stmt);
    return 0;
}
int add_todo(sqlite3 *db, const char *title) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO todos (text, done) VALUES (?, 0)";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    sqlite3_bind_text(stmt, 1, title, -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        fprintf(stderr, "Database query failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 1;
    }
    sqlite3_finalize(stmt);
    return 0;
}

int list_todo(sqlite3 *db) { 
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v3(db, "SELECT * FROM todos", -1, 0, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Query error: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        char x = (sqlite3_column_int(stmt, 2) == 1) ? 'X' : ' ';
        printf("%d: %c %s\n", sqlite3_column_int(stmt, 0), x, sqlite3_column_text(stmt, 1));
    }
    sqlite3_finalize(stmt);
    return 0;
}

int delete_todo(sqlite3 *db, int id) {
    sqlite3_stmt *stmt;
    const char *sql = "DELETE FROM todos WHERE id = ?";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        fprintf(stderr, "Database query failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 1;
    }
    sqlite3_finalize(stmt);
    return 0;
}