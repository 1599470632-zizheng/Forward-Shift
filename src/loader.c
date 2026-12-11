#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "loader.h"
#include "index.h"

Document *find_document(SearchEngine *e, int id) {
    Document *cur = e->documents;
    while (cur != NULL) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

int is_word_char(unsigned char c) {
    if (isalpha(c)) return 1;
    if (c == '\'') return 1;
    return 0;
}

static void trim_apostrophes(char *token) {
    int len = (int)strlen(token);
    int start = 0;
    int end = len - 1;

    while (start <= end && token[start] == '\'') start++;
    while (end >= start && token[end] == '\'') end--;

    int k = 0;
    for (int i = start; i <= end; i++) {
        token[k++] = token[i];
    }
    token[k] = '\0';
}

static int flush_token(SearchEngine *e, Document *d, char *token, int *len) {
    if (*len == 0) return 1;
    token[*len] = '\0';
    trim_apostrophes(token);

    if (token[0] != '\0') {
        if (!add_occurrence(e, d->id, token)) return 0;
        d->total_terms++;
    }
    *len = 0;
    return 1;
}

int index_document(SearchEngine *e, Document *d) {
    FILE *fp = fopen(d->path, "r");
    if (!fp) {
        printf("Warning: cannot open %s\n", d->path);
        return 0;
    }

    char token[MAX_TOKEN];
    int len = 0;
    int ch;

    while ((ch = fgetc(fp)) != EOF) {
        unsigned char uc = (unsigned char)ch;
        if (is_word_char(uc)) {
            if (len < MAX_TOKEN - 1) {
                token[len++] = (char)tolower(uc);
            }
        } else {
            if (!flush_token(e, d, token, &len)) {
                fclose(fp);
                return 0;
            }
        }
    }
    if (!flush_token(e, d, token, &len)) {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    e->total_terms += d->total_terms;
    return 1;
}

int load_collection(SearchEngine *e, const char *manifest) {
    FILE *fp = fopen(manifest, "r");
    if (!fp) {
        printf("Cannot open %s\n", manifest);
        return 0;
    }

    char line[MAX_LINE];
    int next_id = 1;
    Document *tail = NULL;

    while (fgets(line, sizeof(line), fp)) {
        int n = (int)strlen(line);
        while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r')) {
            line[--n] = '\0';
        }
        if (n == 0 || line[0] == '#') continue;

        Document *d = malloc(sizeof(Document));
        if (!d) {
            fclose(fp);
            return 0;
        }
        d->id = next_id++;
        d->path = duplicate_string(line);
        d->total_terms = 0;
        d->unique_terms = 0;
        d->next = NULL;

        if (!d->path) {
            free(d);
            fclose(fp);
            return 0;
        }

        if (e->documents == NULL) {
            e->documents = d;
            tail = d;
        } else {
            tail->next = d;
            tail = d;
        }
        e->document_count++;
    }
    fclose(fp);

    Document *cur = e->documents;
    while (cur != NULL) {
        index_document(e, cur);
        cur = cur->next;
    }
    return 1;
}

static void push_query_term(char terms[][MAX_TOKEN], int *count, char *token) {
    trim_apostrophes(token);
    if (token[0] == '\0') return;
    if (*count >= MAX_QUERY_TERMS) return;

    for (int i = 0; i < *count; i++) {
        if (strcmp(terms[i], token) == 0) return;
    }
    strcpy(terms[*count], token);
    (*count)++;
}

int tokenize_query(const char *query, char terms[][MAX_TOKEN]) {
    int count = 0;
    char token[MAX_TOKEN];
    int len = 0;

    for (int i = 0; query[i] != '\0'; i++) {
        unsigned char uc = (unsigned char)query[i];
        if (is_word_char(uc)) {
            if (len < MAX_TOKEN - 1) {
                token[len++] = (char)tolower(uc);
            }
        } else if (len > 0) {
            token[len] = '\0';
            push_query_term(terms, &count, token);
            len = 0;
        }
    }
    if (len > 0) {
        token[len] = '\0';
        push_query_term(terms, &count, token);
    }
    return count;
}
