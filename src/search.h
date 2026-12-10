#ifndef SEARCH_H
#define SEARCH_H

#include "engine_types.h"

int search_engine(SearchEngine *e, const char *query, SearchResult **out_results, int *out_count);
void perform_search(SearchEngine *e);
void save_results(SearchEngine *e, const char *query, SearchResult *results, int count, int top_k);

void show_statistics(SearchEngine *e);
void save_statistics(SearchEngine *e);
void view_document(SearchEngine *e);

#endif
