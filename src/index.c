#include <stdlib.h>
#include <string.h>
#include "index.h"

char *duplicate_string(const char *s) {
    int n = (int)strlen(s);
    char *p = malloc((size_t)n + 1);
    if (p == NULL) return NULL;
    for (int i = 0; i <= n; i++) {
        p[i] = s[i];
    }
    return p;
}

void init_engine(SearchEngine *e) {
    e->documents = NULL;
    e->index = NULL;
    e->document_count = 0;
    e->total_terms = 0;
    e->posting_count = 0;
    e->unique_terms = 0;
}

void free_engine(SearchEngine *e) {
    Document *d = e->documents;
    while (d != NULL) {
        Document *next = d->next;
        free(d->path);
        free(d);
        d = next;
    }

    TermNode *t = e->index;
    while (t != NULL) {
        TermNode *tn = t->next;
        Posting *p = t->postings;
        while (p != NULL) {
            Posting *pn = p->next;
            free(p);
            p = pn;
        }
        free(t->term);
        free(t);
        t = tn;
    }

    init_engine(e);
}

TermNode *find_term(SearchEngine *e, const char *word) {
    TermNode *t = e->index;
    while (t != NULL) {
        if (strcmp(t->term, word) == 0) return t;
        t = t->next;
    }
    return NULL;
}

TermNode *get_or_create_term(SearchEngine *e, const char *word) {
    TermNode *t = find_term(e, word);
    if (t != NULL) return t;

    t = malloc(sizeof(TermNode));
    if (t == NULL) return NULL;
    t->term = duplicate_string(word);
    if (t->term == NULL) {
        free(t);
        return NULL;
    }
    t->postings = NULL;
    t->next = e->index;
    e->index = t;
    e->unique_terms++;
    return t;
}

int add_occurrence(SearchEngine *e, int doc_id, const char *word) {
    TermNode *t = get_or_create_term(e, word);
    if (t == NULL) return 0;

    Posting *p = t->postings;
    while (p != NULL) {
        if (p->doc_id == doc_id) {
            p->frequency++;
            return 1;
        }
        p = p->next;
    }

    p = malloc(sizeof(Posting));
    if (p == NULL) return 0;
    p->doc_id = doc_id;
    p->frequency = 1;
    p->next = t->postings;
    t->postings = p;
    e->posting_count++;

    Document *d = e->documents;
    while (d != NULL) {
        if (d->id == doc_id) {
            d->unique_terms++;
            break;
        }
        d = d->next;
    }
    return 1;
}
