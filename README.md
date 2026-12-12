# Forward-Shift (COMP1028)

Document search and information retrieval system in C using a linked-list inverted index.

## Build and Run
gcc -std=c11 -O2 -Wall -Wextra -pedantic src/main.c src/index.c src/loader.c src/search.c -o search_engine
./search_engine

## Menu Options
1. Search (prints ranked results and appends to report.txt)
2. Statistics (prints document, term, and posting counts)
3. View document (prints raw text by document ID)
4. Save statistics (writes statistics.txt)
5. Exit

## Team Roles
- Member A: loader.h, loader.c (manifest loading, tokenization)
- Member B: index.h, index.c, engine_types.h, documents/ (inverted index, memory cleanup)
- Member C: search.h, search.c, main.c (scoring, ranking, CLI menu, export)
