# Forward-Shift (COMP1028)

Document search and information retrieval system in standard C using a linked-list inverted index.

## Team Members
- **Li Zizheng (20797593, Team Leader)** — `src/index.h`, `src/index.c`, `src/engine_types.h`, `documents/` (linked-list inverted index, dynamic memory management)
- **Zhou Zihang (20810449)** — `src/loader.h`, `src/loader.c` (manifest loading, tokenization, text normalization)
- **Lu Zeyuan (20806895)** — `src/search.h`, `src/search.c`, `src/main.c` (relevance scoring, `qsort` ranking, CLI menu, file export)

## Build and Run
```bash
gcc -std=c11 -O2 -Wall -Wextra -pedantic src/main.c src/index.c src/loader.c src/search.c -o search_engine
./search_engine