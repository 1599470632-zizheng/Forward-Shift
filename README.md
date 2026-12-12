# Forward-Shift (COMP1028)

Document search and information retrieval system in standard C using a linked-list inverted index.

## Team Members
- **Li Zizheng (20797593, Team Leader)** — `src/index.h`, `src/index.c`, `src/engine_types.h`, `documents/` (linked-list inverted index, dynamic memory management)
- **Zhou Zihang (20810449)** — `src/loader.h`, `src/loader.c` (manifest loading, tokenization, text normalization)
- **Lu Zeyuan (20806895)** — `src/search.h`, `src/search.c`, `src/main.c` (relevance scoring, `qsort` ranking, CLI menu, file export)

## Menu Options
1. Search (prints ranked results and appends to `report.txt`)
2. Statistics (prints document, term, and posting counts)
3. View document (prints raw text by document ID)
4. Save statistics (writes `statistics.txt`)
5. Exit

## Dataset & Testing
- Default sample corpus: `documents.txt` with `documents/doc01.txt`–`doc03.txt` for quick smoke testing.
- Full benchmark test: local `bbcsports_manifest.txt` pointing to `bbcsport/bbcsport/` (`737` documents, `249,785` total terms, `13,396` unique terms, `137,022` postings). Local dataset files and `bench_out/` outputs are excluded from Git via `.gitignore`.