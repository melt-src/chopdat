#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "chopdat.h"

#define MIN_NARGS 2

/* TEST
 *
 * This file only purpose is to test library features. */
int main(int argc, char **argv)
{
    /* arguments parsing */
    if (argc < MIN_NARGS) {
        fprintf(stderr, "error: input file not provided");
        exit(1);
    }

    const char *file_path = argv[1];

    /* reading a file into memory */
    chopdat_buffer *b = chopdat_buffer_create(file_path);

    if (!b) {
        fprintf(stderr, "error: could not read file into memory.\n");
        exit(1);
    }

    size_t s = chopdat_buffer_size(b);
    char *c = chopdat_buffer_content(b);

    printf("\n%ldB\n%s\n", s, c);

    /* =====| PARSING |===== */
    chopdat_csv_table *t = chopdat_csv_file(b);
    chopdat_csv_perror e = chopdat_csv_table_errcode(t);
    int nr = chopdat_csv_table_nrows(t);
    int nc = chopdat_csv_table_ncols(t);
    size_t nt = chopdat_csv_table_ntokens(t);

    switch (e) {
    case -1:
        fprintf(stderr, "error: the table is null\n");
        break;
    case 0:
        printf("file \"%s\" (%d,%d) is well formatted\n", file_path, nr, nc);
        break;
    case 1:
        fprintf(stderr, "error: no data to parse\n");
        break;
    case 2:
        fprintf(stderr, "%s:%d error: invalid syntax\n", file_path, nr);
        break;
    default:
        fprintf(stderr, "bollito\n");
        break;

    }

    double num = 0;
    chopdat_token *giulio = chopdat_csv_table_spit_token(t, 1);
    int output = chopdat_token_to_double(giulio, &num);

    if (output == 1) {
        fprintf(stderr, "error: double: couldn't convert, null token\n");
        exit(1);
    } else if (output == 2) {
        fprintf(stderr, "error: double: couldn't convert, no numeric data found\n");
        exit(1);
    }

    printf("%f\n", num);

    long j = 0;
    chopdat_token *giacomo = chopdat_csv_table_spit_token(t, 3);
    int out = chopdat_token_to_long(giacomo, &j);

    if (out == 1) {
        fprintf(stderr, "error: long: couldn't convert, null token\n");
        exit(1);
    } else if (out == 2) {
        fprintf(stderr, "error: long: couldn't convert, no numeric data found\n");
        exit(1);
    }

    printf("%ld\n", j);

    chopdat_token *mattia = chopdat_csv_table_spit_token(t, 0);
    char bjj[chopdat_token_length(mattia)];
    int hj = chopdat_token_copy(mattia, bjj);

    if (hj == 1) {
        fprintf(stderr, "error: copy: couldn't copy token, null token\n");
        exit(1);
    } else if (hj == 2) {
        fprintf(stderr, "error: copy: couldn't copy token, memcpy failed\n");
        exit(1);
    }

    printf("%s\n", bjj);

    chopdat_csv_table_destroy(t);
    chopdat_buffer_destroy(b);

    return 0;
}
