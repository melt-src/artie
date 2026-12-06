/* artie.c */

#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

#include "artie.h"
#include "chopdat/chopdat.h"
#include "dvector/dvector.h"

#define NOFARGS 3
#define DBPATH "./db/artie.db"

void usage(FILE *stream)
{
    fprintf(stream, "usage: ./artie <-i | -m | -p> <input.csv>\n");
}

artie_error get_file_ext(const char *file_path)
{
    artie_error code = ARTIE_INVEXT;
    const char *ext = strrchr(file_path, '.');

    if (!ext) return code;

    ext = ext + 1;

    if (strcmp(ext, "csv") == 0) {
        code = ARTIE_NOERR;
    }
    return code;
}

int main(int argc, char **argv)
{

    /* arguments parsing */
    if (argc < NOFARGS) {
        usage(stderr);
        fprintf(stderr, "artie: error: option or input file not provided.\n");
        exit(1);
    }

    const char *file_path = argv[2];
    int ext_code = get_file_ext(file_path);

    if (ext_code != ARTIE_NOERR) {
        fprintf(stderr, "artie: error: invalid file extension\n");
        usage(stderr);
        exit(1);
    }

    /* reading the file into memory */
    chopdat_buffer *buffer = chopdat_buffer_create(file_path);

    if (!buffer) {
        fprintf(stderr, "chopdat: error: could not read file into memory.\n");
        exit(1);
    }

    /* extracting tokens */
    chopdat_csv_table *table = chopdat_csv_file(buffer);
    chopdat_csv_perror parse_error = chopdat_csv_table_errcode(table);
    size_t nrows = chopdat_csv_table_nrows(table);

    switch (parse_error) {
    case CHOPDAT_CSV_NOTABLE:
        fprintf(stderr, "chopdat: error: the table is null\n");
        exit(1);
        break;
    case CHOPDAT_CSV_NOERR:
        printf("chopdat: file is well formatted\n");
        break;
    case CHOPDAT_CSV_NULLBUF:
        fprintf(stderr, "chopdat: error: no data to parse\n");
        exit(1);
        break;
    case CHOPDAT_CSV_SYNTAX:
        fprintf(stderr, "chopdat: error: invalid syntax at line %ld\n", nrows);
        exit(1);
        break;
    default:
        fprintf(stderr, "chopdat: error: defaulted for some reason\n");
        exit(1);
        break;
    }

    /* use extracted tokens to fill structs */
    dvector *v = dvector_create();

    if (artie_tok_to_ing(table, v) != ARTIE_NOERR) {
        fprintf(stderr, "artie: error: could not convert tokens.\n");
        return 1;
    }

    /* freeing memory */
    chopdat_csv_table_destroy(table);
    chopdat_buffer_destroy(buffer);

    /* database connection opening and setting */
    sqlite3 *db;

    if (sqlite3_open(DBPATH, &db) != SQLITE_OK) {
        fprintf(stderr,
                "sqlite: error: could not open database: %s.\n",
                sqlite3_errmsg(db));
        exit(1);
    }

    int outq = sqlite3_exec(db, "PRAGMA foreign_keys = ON;", NULL, NULL, NULL);

    if (outq != SQLITE_OK) {
        fprintf(stderr, "sqlite: error: pragma failed %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    /* update database with parsed data */
    sqlite3_stmt *statement;

    for (size_t i = 0; i < nrows; i++) {
    }

    /* closing connection */
    if (sqlite3_close(db) != SQLITE_OK) {
        fprintf(stderr, "could not close database: %s.\n", sqlite3_errmsg(db));
        exit(1);
    }


    return 0;
}

/* artie.c ends here */
