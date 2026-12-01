/* ============================ | --------------- | ============================
 *
 * ChopDat!
 *
 * This header file provides the prototipes of structured data and
 * functions implementing basic text parsing. See doc files for more.
 *
 * ============================ | --------------- | ========================== */

#ifndef CHOPDAT_H
#define CHOPDAT_H

#include <stddef.h>

/* Structured data and data types */
typedef struct chopdat_csv_table chopdat_csv_table;
typedef struct chopdat_token chopdat_token;
typedef struct chopdat_buffer chopdat_buffer;

typedef enum chopdat_csv_perror
{
    CHOPDAT_CSV_NOTABLE = -1,
    CHOPDAT_CSV_NOERR = 0,
    CHOPDAT_CSV_NULLBUF,
    CHOPDAT_CSV_SYNTAX
} chopdat_csv_perror;

/* TODO: make it static */
char *chopdat_slurp_file(const char *, size_t *);

/* BUFFER */
chopdat_buffer *chopdat_buffer_create(const char *);
void chopdat_buffer_destroy(chopdat_buffer *);
/* TODO: does the user actually need theese? */
char *chopdat_buffer_content(const chopdat_buffer *);
int chopdat_buffer_size(const chopdat_buffer *);
/* -- */

/* TOKEN */
chopdat_token *chopdat_token_create(char *);
void chopdat_token_destroy(chopdat_token *);
/* TODO: does the user actually need theese? */
char *chopdat_token_start(const chopdat_token *);
size_t chopdat_token_length(const chopdat_token *);
/* -- */
int chopdat_token_to_long(const chopdat_token *, long *);
int chopdat_token_to_double(const chopdat_token *, double *);
int chopdat_token_copy(const chopdat_token *, char *);

/* CSV TABLE */
/* TODO: about consistency: should the user create and parse separately? */
chopdat_csv_table *chopdat_csv_table_create(void);
void chopdat_csv_table_destroy(chopdat_csv_table *);
size_t chopdat_csv_table_nrows(const chopdat_csv_table *);
size_t chopdat_csv_table_ncols(const chopdat_csv_table *);
size_t chopdat_csv_table_ntokens(const chopdat_csv_table *);
chopdat_csv_perror chopdat_csv_table_errcode(const chopdat_csv_table *);
chopdat_token *chopdat_csv_table_spit_token(chopdat_csv_table *, size_t);
chopdat_csv_table *chopdat_csv_file(chopdat_buffer *);

#endif /* CHOPDAT_H */

/* chopdat.h ends here */
