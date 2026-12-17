#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

sqlite3* databaseconnection(void);
int databasequery(sqlite3 *db);
int createTable(sqlite3 *db);
int add_todo(sqlite3 *db, const char *title);
int list_todo(sqlite3 *db);
int delete_todo(sqlite3 *db, int id);
#endif // DATABASE_H