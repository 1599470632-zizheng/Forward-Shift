#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "search.h"
#include "index.h"
#include "loader.h"

static int cmp_res(const void *a, const void *b) {
    const SearchResult *x = (const SearchResult *)a;
    const SearchResult *y = (const SearchResult *)b;
    if (x->score > y->score) return -1;
    if (x->score < y->score) return 1;
    if (x->doc_id < y->doc_id) return -1;
    if (x->doc_id > y->doc_id) return 1;
    return 0;
}

static void add_matched(char *buf, size_t cap, const char *word) {
    if (buf[0] != '\0') {
        if (strlen(buf) + 2 < cap) {
            strcat(buf, ", ");
        }
    }
    size_t left = cap - strlen(buf) - 1;
    if (left > 0) {
        strncat(buf, word, left);
    }
}

int search_engine(SearchEngine *e, const char *query, SearchResult **out_results, int *out_count) {
    char terms[MAX_QUERY_TERMS][MAX_TOKEN];
    int n_terms = tokenize_query(query, terms);

    int n_docs = e->document_count;
    long *scores = malloc((size_t)(n_docs + 1) * sizeof(long));
    char (*matched)[1024] = malloc((size_t)(n_docs + 1) * sizeof(*matched));
    if (!scores || !matched) {
        free(scores);
        free(matched);
        return 0;
    }
    for (int i = 0; i <= n_docs; i++) {
        scores[i] = 0;
        matched[i][0] = '\0';
    }

    for (int i = 0; i < n_terms; i++) {
        TermNode *t = find_term(e, terms[i]);
        if (t == NULL) continue;
        Posting *p = t->postings;
        while (p != NULL) {
            scores[p->doc_id] += p->frequency;
            add_matched(matched[p->doc_id], sizeof(matched[p->doc_id]), terms[i]);
            p = p->next;
        }
    }

    int hits = 0;
    for (int i = 1; i <= n_docs; i++) {
        if (scores[i] > 0) hits++;
    }

    SearchResult *res = malloc((size_t)(hits > 0 ? hits : 1) * sizeof(SearchResult));
    if (!res) {
        free(scores);
        free(matched);
        return 0;
    }

    int k = 0;
    for (int i = 1; i <= n_docs; i++) {
        if (scores[i] > 0) {
            res[k].doc_id = i;
            res[k].score = scores[i];
            strcpy(res[k].matched, matched[i]);
            k++;
        }
    }
    qsort(res, (size_t)k, sizeof(SearchResult), cmp_res);

    free(scores);
    free(matched);
    *out_results = res;
    *out_count = k;
    return n_terms;
}

void save_results(SearchEngine *e, const char *query, SearchResult *results, int count, int top_k) {
    FILE *fp = fopen("report.txt", "a");
    if (!fp) {
        printf("Cannot write report.txt\n");
        return;
    }
    int limit = count < top_k ? count : top_k;
    fprintf(fp, "\nQuery: %s\n", query);
    fprintf(fp, "Rank\tDoc\tScore\tMatched\n");
    for (int i = 0; i < limit; i++) {
        Document *d = find_document(e, results[i].doc_id);
        const char *path = (d != NULL) ? d->path : "?";
        fprintf(fp, "%d\t%s\t%ld\t%s\n", i + 1, path, results[i].score, results[i].matched);
    }
    fclose(fp);
    printf("Saved to report.txt\n");
}

void perform_search(SearchEngine *e) {
    char query[MAX_LINE];
    char buf[32];
    int top_k = DEFAULT_TOP_K;

    printf("Query: ");
    if (!fgets(query, sizeof(query), stdin)) return;
    query[strcspn(query, "\r\n")] = '\0';
    if (query[0] == '\0') {
        printf("Empty query.\n");
        return;
    }

    printf("Top K (enter for %d): ", DEFAULT_TOP_K);
    if (fgets(buf, sizeof(buf), stdin) && buf[0] != '\n') {
        int k = atoi(buf);
        if (k > 0 && k <= 1000) top_k = k;
    }

    SearchResult *results = NULL;
    int count = 0;
    int n_terms = search_engine(e, query, &results, &count);
    if (n_terms == 0) {
        printf("No valid terms.\n");
        free(results);
        return;
    }
    if (count == 0) {
        printf("No matching docs.\n");
        free(results);
        return;
    }

    printf("\nRank  Score  Document                    Matched\n");
    int show = count < top_k ? count : top_k;
    for (int i = 0; i < show; i++) {
        Document *d = find_document(e, results[i].doc_id);
        const char *path = (d != NULL) ? d->path : "?";
        printf("%-5d %-6ld %-27s %s\n", i + 1, results[i].score, path, results[i].matched);
    }
    save_results(e, query, results, count, top_k);
    free(results);
}

void show_statistics(SearchEngine *e) {
    printf("\nDocs: %d | Terms: %ld | Unique: %d | Postings: %ld\n",
           e->document_count, e->total_terms, e->unique_terms, e->posting_count);
    Document *d = e->documents;
    while (d != NULL) {
        printf("  [%d] %s (%ld terms, %ld unique)\n", d->id, d->path, d->total_terms, d->unique_terms);
        d = d->next;
    }
}

void save_statistics(SearchEngine *e) {
    FILE *fp = fopen("statistics.txt", "w");
    if (!fp) {
        printf("Cannot write statistics.txt\n");
        return;
    }
    fprintf(fp, "docs=%d,total_terms=%ld,unique_terms=%d,postings=%ld\n",
            e->document_count, e->total_terms, e->unique_terms, e->posting_count);
    for (Document *d = e->documents; d; d = d->next) {
        fprintf(fp, "%d,%s,%ld,%ld\n", d->id, d->path, d->total_terms, d->unique_terms);
    }
    fclose(fp);
    printf("Saved to statistics.txt\n");
}

void view_document(SearchEngine *e) {
    int id = 0;
    char line[MAX_LINE];
    printf("Doc ID: ");
    if (scanf("%d", &id) != 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Bad ID.\n");
        return;
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    Document *d = find_document(e, id);
    if (!d) {
        printf("Not found.\n");
        return;
    }
    FILE *fp = fopen(d->path, "r");
    if (!fp) {
        printf("Cannot open file.\n");
        return;
    }
    printf("\n--- %s ---\n", d->path);
    while (fgets(line, sizeof(line), fp)) {
        fputs(line, stdout);
    }
    fclose(fp);
}
